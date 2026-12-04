// The lock of the CRI middleware (ADX, Sofdec) in Dead or Alive 3 and Dead or Alive Xtreme Beach Volleyball.
//
// Theirs is made of scheduling (DOAX 0x189C40 / 0x189C80, DOA3 0x16A450 / 0x16A490): the first to enter keeps its priority
// in one global, goes to 16 and resumes a thread that only counts, at priority 2, so that nobody below runs while the
// holder sleeps; the last to leave suspends that thread and goes back to the priority kept. Here that fails in two ways:
//  - the one leaving has counted down to 0 and then waits for the host in NtSuspendThread: another thread enters and
//    overwrites the priority kept. In Xtreme the main thread was left with another's, -2, in 12 of 13 runs;
//  - the counting thread then starves the main thread, and any thread that holds a lock of the host's (its heap, the log)
//    the holder may need (run/r097_perf, r106_doax: the game stood still).
// So a lock with an owner instead. The holder still goes to 16, its own priority kept with it; the counting thread is never
// resumed.
#include "build_profile.h"
#include "kernel/kexports.h"
#include "kernel/ktable.h"
#include "kernel/nt.h"
#include "xthread.h"

#include <chrono>
#include <condition_variable>
#include <mutex>

namespace {

std::mutex g_m;
std::condition_variable g_free;
DWORD g_owner;
int g_depth;
int g_priority;              // the owner's, before it entered
thread_local int t_passed;   // entered without owning it (below)

void __cdecl cri_lock(void *)
{
    const DWORD me = GetCurrentThreadId();
    {
        std::unique_lock<std::mutex> lk(g_m);
        if (g_owner == me) {
            g_depth++;
            return;
        }
        // The original lets a thread in whenever it runs at all. One the holder waits for would hang here, so it passes too
        if (t_passed || !g_free.wait_for(lk, std::chrono::seconds(1), [] { return !g_owner; })) {
            if (!t_passed++) KNOTE_ONCE("CRI lock: held for a second by thread %lu, thread %lu goes on without it", g_owner, me);
            return;
        }
        g_owner = me;
        g_depth = 1;
    }
    XThread *t = xthread_current();
    g_priority = t->base_priority; // ours alone while we own it
    xk::KeSetBasePriorityThread(xthread_kthread(t), 16);
}

void __cdecl cri_unlock(void *)
{
    int priority;
    {
        std::lock_guard<std::mutex> lk(g_m);
        if (g_owner != GetCurrentThreadId()) {
            if (t_passed) t_passed--;
            else KNOTE_ONCE("CRI lock: left by thread %lu, which does not hold it", GetCurrentThreadId());
            return;
        }
        if (--g_depth) return;
        priority = g_priority;
        g_owner = 0;
    }
    g_free.notify_one();
    xk::KeSetBasePriorityThread(xthread_kthread(xthread_current()), priority);
}

} // namespace

bool install_cri_lock(const BuildProfile &profile)
{
    if (!profile.cri_lock) return true;
    const struct {
        uint32_t at;
        uint8_t first[2];
        void *to;
    } hooks[] = {{profile.cri_lock, {0xA1, 0}, (void *)&cri_lock}, {profile.cri_unlock, {0xFF, 0x0D}, (void *)&cri_unlock}};
    for (const auto &h : hooks) {
        uint8_t *p = (uint8_t *)(uintptr_t)h.at;
        if (p[0] != h.first[0] || (h.first[1] && p[1] != h.first[1])) { // mov eax, [count] / dec [count]
            logf("kernel: the CRI lock's code is not at 0x%08x", h.at);
            return false;
        }
        DWORD old;
        VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
        p[0] = 0xE9;
        *(int32_t *)(p + 1) = (int32_t)((uintptr_t)h.to - (uintptr_t)(p + 5));
        VirtualProtect(p, 5, old, &old);
        FlushInstructionCache(GetCurrentProcess(), p, 5);
    }
    logf("kernel: the CRI library's lock (0x%08x, 0x%08x) is the port's", profile.cri_lock, profile.cri_unlock);
    return true;
}
