#include "strings.h"

Lang g_lang = Lang::Zh;

namespace {

struct Pair {
    const wchar_t *zh, *en;
};

const Pair kText[] = {
#define X(name, zh, en) {zh, en},
#include "strings.inc"
#undef X
};
static_assert(sizeof kText / sizeof kText[0] == (size_t)Str::Count, "one text per name");

} // namespace

const wchar_t *S(Str s) { return g_lang == Lang::Zh ? kText[(int)s].zh : kText[(int)s].en; }
