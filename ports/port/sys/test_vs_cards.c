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
            assert(!vc_card(i)->neg && vc_pay(i) == 0);
            for (k = 0; k < 0; k++) {
            }
        }
        for (i = n = 0; i < 6; i++, n++) {
            assert(vc_turn() == order[i]);
            while (!vc_ok(n)) {
                n++;
            }
            assert(vc_take(n));
            assert(!vc_take(n));
        }
        assert(vc_turn() == -1 && !vc_take(VC_POOL - 1));
        for (i = n = 0; i < VC_FAMILIES; i++) {
            n += vc_held(0, i);
        }
        assert(n == 3);
        vc_perk(1, 0);
        assert(vc_turn() == 1 && vc_count() == VC_OFFER);
        for (i = 0; !vc_take(i); i++) {
        }
        assert(vc_turn() == -1);
        for (i = n = 0; i < VC_FAMILIES; i++) {
            n += vc_held(1, i);
        }
        assert(n == 4);
        for (i = 1; i < 40; i++) {
            assert(vc_hit(i, 0, 1, 2) >= 1);
        }
    }
    /* demerits and the rare cards turn up, pay and show their change; the team questions stay in bounds */
    {
        int paid = 0, rare = 0;
        char a[24], b[24], l1[24], l2[24];
        vc_reset();
        for (seed = 1; seed < 4000; seed++) {
            vc_perk(0, 1);
            for (i = 0; i < VC_OFFER; i++) {
                const VcCard* c = vc_card(i);
                rare += c->family >= VC_ASSIST_WAIT;
                paid += vc_pay(i) > 0;
                assert((vc_pay(i) > 0) == (c->neg != 0));
                vc_lines(i, l1, l2, sizeof l1);
                assert(l1[0] && l2[0]);
                if (c->family != VC_START && vc_ok(i)) {
                    assert(vc_change(i, a, b, sizeof a));
                }
            }
            if (seed < 40) {
                for (i = 0; i < VC_OFFER && !vc_take(i); i++) {
                }
            }
            assert(vc_assist_extra(0) == 0 || vc_assist_extra(0) == 1);
            assert(vc_assist_wait(40, 0) >= 0 && vc_red_reload(50, 0) >= 1 && vc_red_reload(50, 0) <= 201);
        }
        assert(paid > 100 && rare > 100);
    }

    vc_reset();
    assert(vc_assist_wait(40, 0) == 40 && vc_red_reload(50, 1) == 50 && !vc_regen_tick(0));
    assert(vc_hit(100, 0, 1, 2) == 100);
    puts("vs_cards: ok");
    return 0;
}
