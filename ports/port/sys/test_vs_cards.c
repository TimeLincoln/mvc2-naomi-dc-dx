#include <assert.h>
#include <stdio.h>

#include "vs_cards.h"

int main(void) {
    static const int order[6] = { 0, 1, 1, 0, 0, 1 };
    int i, k, n;
    unsigned seed;

    vc_reset();
    assert(vc_turn() == -1 && vc_hit(20, 0, 1, 3) == 20 && vc_chip(2, 0, 1) == 2 && vc_gain(8, 0) == 8);
    for (seed = 1; seed < 200; seed++) {
        vc_draft(seed);
        assert(vc_count() == VC_POOL);
        for (i = 0; i < VC_POOL; i++) {
            for (k = 0; k < i; k++) {
                assert(vc_card(i)->family != vc_card(k)->family || vc_card(i)->value != vc_card(k)->value);
            }
        }
        for (i = 0; i < 6; i++) {
            assert(vc_turn() == order[i]);
            assert(vc_take(i));
            assert(!vc_take(i));
        }
        assert(vc_turn() == -1 && !vc_take(7));
        for (i = n = 0; i < VC_FAMILIES; i++) {
            n += vc_held(0, i);
        }
        assert(n == 3);
        vc_perk(1);
        assert(vc_turn() == 1 && vc_count() == VC_OFFER);
        assert(vc_take(0) && vc_turn() == -1);
        for (i = n = 0; i < VC_FAMILIES; i++) {
            n += vc_held(1, i);
        }
        assert(n == 4);
        for (i = 1; i < 40; i++) {
            assert(vc_hit(i, 0, 1, 2) >= 1);
        }
    }
    vc_reset();
    assert(vc_hit(100, 0, 1, 2) == 100);
    puts("vs_cards: ok");
    return 0;
}
