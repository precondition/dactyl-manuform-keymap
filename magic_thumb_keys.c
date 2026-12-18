#include QMK_KEYBOARD_H
#include "precondition_keymap.h"

/* Magic rules version 6.0 */

/*
 * "Magic key" is AKL jargon (https://layouts.wiki/reference/terminology/magic/).
 * Not to be confused with QMK magic keycodes (https://docs.qmk.fm/keycodes_magic)
 */

/*
 * Percentages are given relative to ngram class in a corpus composed of my
 * keylogs, and shell commands:
 * « 1 » (frequency percentage among all unigrams/monograms)
 * « 12 » (frequency percentage among all bigrams),
 * « 123 » (frequency percentage among all trigrams),
 * « 1_3 » (frequency percentage of « 1 » <something> « 3 » among all skip-1-grams)
 * etc.
 */

#include "get_closest_home_keypos.c"

void summon_same_finger_home_key(const keypos_t keypos) {
    const keypos_t home_keypos = get_closest_home_keypos(keypos);
    const uint16_t home_keycode = keymap_key_to_keycode(layer_switch_get_layer(home_keypos), home_keypos);
    if (QK_MOD_TAP <= home_keycode && home_keycode <= QK_MOD_TAP_MAX) {
        tap_code(GET_TAP_KC(home_keycode));
        last_summoned_keycode = GET_TAP_KC(home_keycode);
    } else {
        tap_code16(home_keycode);
        last_summoned_keycode = home_keycode;
    }
}

// Whether the last G MAGIC_L summoned « git␣ » rather than « gs␣ »: both end
// with a space, so last_summoned_keycode cannot tell them apart.
static bool has_summoned_git = false;

// Type n backticks. The backtick is a dead key on some layouts, hence the
// delay and the space.
static void tap_backticks(uint8_t n) {
    for (uint8_t i = 0; i < n; ++i) {
        tap_code_delay(KC_GRAVE, DEAD_KEY_TAP_DELAY);
        if (base_dead_keys) {
            tap_code_delay(KC_SPACE, DEAD_KEY_TAP_DELAY);
        }
    }
}

void process_magic_key_left(void) {
    const uint16_t penultimate_keycode = prev_keycode(1) == MAGIC_L || prev_keycode(1) == MAGIC_R ? last_summoned_keycode : prev_keycode(1);
    switch (prev_keycode(0)) {

        case KC_A:
        case HOME_A:
            switch (penultimate_keycode) {
                case KC_SPACE:
                case KC_M:
                case KC_F:
                case KC_H:
                case KC_QUOTE:
                case KC_K:
                    // rationale: avoid SFB.
                    // ngram: « ao » (0.00980%)
                    // examples: « août », « lmao »,  « chaos », « kaomoji »
                    tap_code(KC_O);
                    last_summoned_keycode = KC_O;
                    break;

                default:
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_B:
            switch (penultimate_keycode) {
                case KC_SEMICOLON:
                case KC_COLON:
                case KC_M:
                case KC_K:
                    // rationale: avoid SFB.
                    // ngram: « bd » (0.01193%)
                    // examples: « :bd » (buffer delete), « lambda », « kbd »
                    tap_code(KC_D);
                    last_summoned_keycode = KC_D;
                    break;

                default:
                    // examples: « about », « obtention »
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_C:
            summon_same_finger_home_key(prev_keypos(0));
            tap_code(KC_SPACE);
            last_summoned_keycode = KC_SPACE;
            break;

        case KC_E:
        case HOME_E:
            switch (penultimate_keycode) {
                case KC_B:
                    // rationale: reduce typing and typos.
                    // ngram: « between␣ »
                    tap_code(KC_T);
                    tap_code(KC_W);
                    tap_code(KC_E);
                    tap_code(KC_E);
                    tap_code(KC_N);
                    tap_code(KC_SPACE);
                    last_summoned_keycode = KC_SPACE;
                    break;

                case KC_R:
                case HOME_R:
                    /*
                     * « rex » (0.00018%) < « req » (0.01271%)
                     */
                    tap_code(KC_Q);
                    last_summoned_keycode = KC_Q;
                    break;

                case KC_V:
                    // rationale: avoid SFS.
                    // ngram: « ved␣ » (TODO%)
                    // examples: « moved »,  « removed »,  « served »,  « solved »
                    tap_code(KC_D);
                    tap_code(KC_SPACE);
                    last_summoned_keycode = KC_SPACE;
                    break;

                default:
                    // rationale: avoid SFS.
                    // ngram: « e<sym> » (0.10403%)
                    // examples: TODO
                    //set_oneshot_layer(_SYM, ONESHOT_START);
                    //last_summoned_keycode = OSL(_SYM);
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_G: {
            // A key pressed with Ctrl, LAlt or GUI is a keyboard shortcut, not
            // a typed letter, e.g. Ctrl+U to clear the command line.
            const bool is_after_shortcut = prev_mods[1] & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT));
            switch (is_after_shortcut ? KC_NO : GET_TAP_KC(penultimate_keycode)) {

                case KC_A: // « args »
                case KC_E: // « begs »
                case KC_U: // « bugs »
                case KC_I: // « configs »
                case KC_O: // « logs »
                case KC_M: // « imgs »
                case KC_N: // « things »
                case KC_R: // « args »
                    // rationale: avoid SFB.
                    // ngram: « gs␣ » (0.009239%)
                    // examples: « things in », « settings and », « main(args string[]) »
                    tap_code(KC_S);
                    tap_code(KC_SPACE);
                    last_summoned_keycode = KC_SPACE;
                    has_summoned_git = false;
                    break;

                default:
                    // rationale: reduce typing.
                    // ngram: « git␣ » (0.30964%)
                    // examples: « git st », « git add », « git commit »
                    tap_code(KC_I);
                    tap_code(KC_T);
                    tap_code(KC_SPACE);
                    last_summoned_keycode = KC_SPACE;
                    has_summoned_git = true;
                    break;
            }
            break;
        }

        case KC_I:
        case HOME_I:
            switch (penultimate_keycode) {
                case KC_SPACE:
                    // rationale: avoid SFS.
                    // ngram: « ␣⇧I␣w »
                    // examples: « I was »,  « I would »,  « I want »,  « I wonder », « I wish »
                    tap_code(KC_SPACE);
                    tap_code(KC_W);
                    last_summoned_keycode = KC_W;
                    break;

                default:
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_L:
            // examples: « alors »
            summon_same_finger_home_key(prev_keypos(1));
            break;

        case KC_N:
        case HOME_N:
            if ((penultimate_keycode == KC_A || penultimate_keycode == HOME_A) && prev_keycode(2) != KC_E && prev_keycode(2) != HOME_E) {
                // rationale: avoid SFS.
                // ngram: « ano » (TODO%)
                // examples: « another »,  « piano »,  « anonyme »,  « nano »
                tap_code(KC_O);
                last_summoned_keycode = KC_O;
            } else {
                // rationale: avoid SFB:
                // ngram: « nly␣ » (0.01736%)
                // examples: « only if »,  « only one »,  « cleanly undo »,  « certainly helps »
                tap_code(KC_L);
                tap_code(KC_Y);
                tap_code(KC_SPACE);
                last_summoned_keycode = KC_SPACE;
            }
            break;

        case KC_O:
            switch (penultimate_keycode) {
                case KC_T:
                case HOME_T:
                case KC_L:
                    /*
                     * « top » (0.015466%) > « toa » (0.000580%)
                     * « lon » (0.02627%) > « loa » (0.0092%)
                     */
                    summon_same_finger_home_key(prev_keypos(1));
                    break;

                default:
                    summon_same_finger_home_key(prev_keypos(0));
                    break;
            }
            break;

        case KC_Q:
            // rationale: TODO
            // ngram: « q! » (TODO%)
            // examples: « :q!⏎ »
            tap_code16(KC_EXLM);
            last_summoned_keycode = KC_EXLM;
            break;

        case KC_R:
        case HOME_R:
            // rationale: avoid SFB and SKB.
            // ngram: « rr » (0.09392%)
            // examples: « bizarre », « correct », « erreur », « array »
            tap_code(KC_R);
            last_summoned_keycode = KC_R;
            break;

        case KC_T:
        case HOME_T:
            // rationale: avoid SFS.
            // ngram: « ted » (0.04675%)
            // examples: « expected », « dedicated », « accented »
            tap_code(KC_E);
            tap_code(KC_D);
            tap_code(KC_SPACE);
            last_summoned_keycode = KC_SPACE;
            break;

        case KC_U:
            switch (penultimate_keycode) {
                case KC_K:
                    // rationale: avoid SFS
                    // ngram: « kub » (TODO%)
                    // examples: « kubectl », « kubernetes », « kubelet »
                    tap_code(KC_B);
                    last_summoned_keycode = KC_B;
                    break;

                default:
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_V:
            // rationale: avoid SFB.
            // ngram: « vb » (TODO%)
            // examples: « vb » (enter visual mode, go back once), « file.vb », « VB.NET », « VBA »
            tap_code(KC_B);
            last_summoned_keycode = KC_B;
            break;

        case KC_W:
            // rationale: avoid row skip scissor.
            // ngram: « wo » (0.07773%)
            // examples: « work »,  « two »,  « won't »,  « word »
            tap_code(KC_O);
            last_summoned_keycode = KC_O;
            break;

        case KC_X:
            // rationale: avoid SKB and SFB.
            // ngram: « xx » (0.02115%)
            // examples: « xx » (delete 2 chars in Vim), « xxd »,  « `xxx_ENABLE »
            /*
             * « xr » (0.00070%) < « xx » (0.02115%)
             */
            tap_code(KC_X);
            last_summoned_keycode = KC_X;
            break;

        case KC_Z:
            // rationale: avoid SFB.
            // ngram: « zt » (0.00007%)
            // examples: « zt » (reposition current line at top of the window, see :help scroll-cursor)
            /*
             * The frequency of the bigram might look abysmally small but
             * that's because I never used vim folds before my job. Obviously,
             * I cannot run a key logger on my work computer without raising
             * alarms in the IT department so I cannot gather more
             * representative figures.
             */
            tap_code(KC_T);
            last_summoned_keycode = KC_T;
            break;

        case KC_RPRN:
            // rationale: reduce typing.
            // ngram: « ); » (TODO%)
            // examples: TODO
            tap_code(KC_SEMICOLON);
            last_summoned_keycode = KC_SEMICOLON;
            break;

        case KC_LCBR:
            // rationale: avoid SKB.
            // ngram: « {⏎ » (TODO%)
            // examples: TODO
            tap_code(KC_ENTER);
            last_summoned_keycode = KC_ENTER;
            break;

        case KC_COLN:
            // rationale: avoid LSB and SFS.
            // ngram: « :find␣ » (TODO%)
            // examples: TODO
            tap_code(KC_F);
            tap_code(KC_I);
            tap_code(KC_N);
            tap_code(KC_D);
            tap_code(KC_SPACE);
            last_summoned_keycode = KC_SPACE;
            break;

        case KC_PERCENT:
            // rationale: reduce typing.
            // ngram: « %s/\v//gc »
            tap_code(KC_S);
            tap_code(KC_SLASH);
            tap_code(KC_BACKSLASH);
            tap_code(KC_V);
            tap_code(KC_SLASH);
            tap_code(KC_SLASH);
            tap_code(KC_G);
            tap_code(KC_C);
            tap_code(KC_LEFT);
            tap_code(KC_LEFT);
            tap_code(KC_LEFT);
            tap_code(KC_LEFT);
            last_summoned_keycode = KC_LEFT;
            break;

        case KC_GRAVE:
            // rationale: typing reduction.
            // ngram: « ```⇧⏎<paste>⇧⏎``` »
            // examples: pasting code in a Markdown code block in a chat box
            /*
             * Shift+Enter makes a new line without sending the message in chat
             * apps. On MAGIC_L rather than MAGIC_R because the backtick is
             * typed on SYM, held with the right thumb.
             */
            tap_backticks(2);
            tap_code16(S(KC_ENTER));
            tap_code16(PASTE);
            tap_code16(S(KC_ENTER));
            tap_backticks(3);
            last_summoned_keycode = KC_GRAVE;
            break;

        case KC_TILDE:
            // rationale: typing reduction.
            // ngram: « ~/. » (0.00291%)
            // examples: « ~/.vimrc », « ~/.config »
            tap_code(KC_SLASH);
            tap_code(KC_DOT);
            last_summoned_keycode = KC_DOT;
            break;

        case KC_LABK:
        case KC_RABK:
        case KC_PIPE:
            // rationale: avoid SFB.
            // ngram: « << », « >> », « || »
            // examples: quotes, indent actions
            tap_code16(prev_keycode(0));
            last_summoned_keycode = prev_keycode(0);
            break;

        case KC_ESC:
            // rationale: avoid SFS and reduce typing.
            // ngram: « ⎋:x⏎ »
            tap_code16(KC_COLON);
            tap_code(KC_X);
            tap_code(KC_ENTER);
            last_summoned_keycode = KC_ENTER;
            break;

        case MAGIC_R:
            // rationale: avoid SFB.
            // ngram: « <MAGIC_R>e »
            tap_code(KC_E);
            last_summoned_keycode = KC_E;
            break;

        default:
            summon_same_finger_home_key(prev_keypos(0));
            break;

    }
}


void process_magic_key_right(void) {
    const uint16_t penultimate_keycode = prev_keycode(1) == MAGIC_L || prev_keycode(1) == MAGIC_R ? last_summoned_keycode : prev_keycode(1);
    const bool is_preceded_by_the = prev_keycode(1) == MAGIC_R && prev_keycode(2) == KC_SPACE;
    switch (prev_keycode(0)) {

        case KC_A:
        case HOME_A:
            switch (penultimate_keycode) {
                case KC_SPACE:
                case KC_M:
                case KC_F:
                case KC_H:
                case KC_QUOTE:
                case KC_K:
                    // rationale: avoid SFB.
                    // ngram: « ao » (0.00980%)
                    // examples: « août », « lmao »,  « chaos », « kaomoji »
                    tap_code(KC_O);
                    last_summoned_keycode = KC_O;
                    break;

                default:
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_C:
            // rationale: avoid SFS.
            // ngram: « ces » (0.03377%)
            // examples: « ␣ces␣ »,  « access »,  « exercices »,  « process »
            tap_code(KC_E);
            tap_code(KC_S);
            last_summoned_keycode = KC_S;
            break;

        case KC_D:
            if ((penultimate_keycode == KC_N || penultimate_keycode == HOME_N) && prev_keycode(2) == KC_U) {
                // rationale: typing reduction.
                // ngram: « understand » (TODO%)
                // examples: « understand »,  « understanding »,  « misunderstand »
                tap_code(KC_E);
                tap_code(KC_R);
                tap_code(KC_S);
                tap_code(KC_T);
                tap_code(KC_A);
                tap_code(KC_N);
                tap_code(KC_D);
                last_summoned_keycode = KC_D;
            } else {
                // rationale: typing & typo reduction.
                // ngram: « description » (TODO%)
                // examples: « description »,  « descriptions »
                /*
                 * Replaces « dev »: its SFS is not too bad whereas « description »
                 * is a lot more frequent and annoying to type.
                 */
                tap_code(KC_E);
                tap_code(KC_S);
                tap_code(KC_C);
                tap_code(KC_R);
                tap_code(KC_I);
                tap_code(KC_P);
                tap_code(KC_T);
                tap_code(KC_I);
                tap_code(KC_O);
                tap_code(KC_N);
                last_summoned_keycode = KC_N;
            }
            break;

        case KC_F:
            switch (penultimate_keycode) {
                case KC_I:
                case HOME_I:
                    // rationale: avoid SFS.
                    // ngram: « ify » (0.00332%)
                    // examples: « specify »,  « modify »,  « simplify »
                    tap_code(KC_Y);
                    last_summoned_keycode = KC_Y;
                    break;

                default:
                    // rationale: avoid SFB.
                    // ngram: « f" » (TODO%)
                    // examples: « f"python interpolated f-string" »
                    tap_code16_delay(KC_DOUBLE_QUOTE, DEAD_KEY_TAP_DELAY);
                    if (base_dead_keys) {
                        tap_code_delay(KC_SPACE, DEAD_KEY_TAP_DELAY);
                    }
                    last_summoned_keycode = KC_DOUBLE_QUOTE;
                    break;
            }
            break;

        case KC_G:
            if (prev_keycode(1) == KC_SLASH) {
                // « :%s/re/p/gc »
                tap_code(KC_C);
                last_summoned_keycode = KC_C;
            } else {
                // rationale: avoid SFS.
                // ngram: « ges » (0.02286%)
                // examples: « messages »,  « changes »,  « pages »,  « gestion »
                tap_code(KC_E);
                tap_code(KC_S);
                last_summoned_keycode = KC_S;
            }
            break;

        case KC_H:
            // rationale: typing & typo reduction (too many accidental h⏎ and oh⏎)
            // ngram: « how » (0.02984%)
            // examples: « how »,  « show », « somehow », « however »
            tap_code(KC_O);
            tap_code(KC_W);
            last_summoned_keycode = KC_W;
            break;

        case KC_I:
        case HOME_I:
            switch (penultimate_keycode) {
                case KC_H:
                    // rationale: avoid SFS.
                    // ngram: « hif »
                    // examples: « shift », « Ctrl+Shift », « chiffre »
                    tap_code(KC_F);
                    last_summoned_keycode = KC_F;
                    break;

                case KC_G:
                    // rationale: avoid SFS.
                    // ngram: « gic »
                    // examples: « logic »,  « magic »,  « logical »,  « logiciel »
                    tap_code(KC_C);
                    last_summoned_keycode = KC_C;
                    break;

                default:
                    // rationale: avoid SFS.
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_J:
            // rationale: avoid SFS-2.
            // ngram: « jour » (TODO%)
            // examples: « jour », « bonjour », « aujourd'hui », « journey »
            tap_code(KC_O);
            tap_code(KC_U);
            tap_code(KC_R);
            last_summoned_keycode = KC_R;
            break;

        case KC_L:
            switch (prev_keycode(1)) {
                case KC_A:
                case HOME_A:
                    // examples: « along »,  « alone »,  « alongside »,   « pantalon »,   « standalone »,
                    tap_code(KC_O);
                    tap_code(KC_N);
                    last_summoned_keycode = KC_N;
                    break;

                default:
                    // rationale: avoid SFB.
                    // examples: « ln -s »
                    summon_same_finger_home_key(prev_keypos(0));
                    break;
            }
            break;

        case KC_M:
            // rationale: avoid SFS.
            // ngram: « m␣" » (TODO%)
            // examples: « git commit -m "msg" »
            tap_code(KC_SPACE);
            tap_code16_delay(KC_DOUBLE_QUOTE, DEAD_KEY_TAP_DELAY);
            if (base_dead_keys) {
                tap_code_delay(KC_SPACE, DEAD_KEY_TAP_DELAY);
            }
            last_summoned_keycode = KC_DOUBLE_QUOTE;
            break;

        case KC_N:
        case HOME_N:
            // rationale: avoid SFS.
            // ngram: « nal » (0.02550%)
            // examples: "final",  "terminal",  "personally",  "original", "national"
            /*
             * Especially important to avoid the double SFS in « onal ».
             */
            tap_code(KC_A);
            tap_code(KC_L);
            last_summoned_keycode = KC_L;
            break;

        case KC_O:
            // rationale: avoid SFB.
            // ngram: « ow » (0.10844%)
            // examples: « how »,  « know »,  « down »,  « now »,  « Windows »
            tap_code(KC_W);
            last_summoned_keycode = KC_W;
            break;

        case KC_P:
            // rationale: avoid SFB.
            // ngram: « pd » (0.01643%)
            // examples: « update »,  « pdf »,  « pdt »,  « dropdown »,  « pd.DataFrame »
            tap_code(KC_D);
            last_summoned_keycode = KC_D;
            if (penultimate_keycode == KC_U) {
                // Make typing « update » and « updating » more comfortable.
                tap_code(KC_A);
                tap_code(KC_T);
                tap_code(KC_E);
                last_summoned_keycode = KC_E;
            }
            break;

        case KC_R:
        case HOME_R:
            // rationale: avoid SFS.
            // ngram: « ree » (0.02534%)
            // examples: « free »,  « screen »,  « three »,  « freeze »
            /*
             * The most frequent letter preceding « ee » is R but various
             * constraints and design choices led R to occupy the same finger
             * as ↻. This magic rules fixes the deficiency.
             */
            // to make it easier to type « there » without SFS.
            tap_code(KC_E);
            if (!is_preceded_by_the) {
                tap_code(KC_E);
            }
            last_summoned_keycode = KC_E;
            break;

        case KC_S:
        case HOME_S:
            // rationale: avoid SFB.
            // ngram: « sg » (0.00539%)
            // examples: « msg », « disgusted »,  « disguised »
            if (is_preceded_by_the) {
                // to make it easier to type « these » without SFS.
                tap_code(KC_E);
                last_summoned_keycode = KC_E;
            } else {
                tap_code(KC_G);
                last_summoned_keycode = KC_G;
            }
            break;

        case KC_T:
        case HOME_T:
            switch (penultimate_keycode) {
                default:
                    summon_same_finger_home_key(prev_keypos(0));
                    break;
            }
            break;

        case KC_W:
            // rationale: avoid ring-pinky outer row skip and SFS.
            // ngram: « would » (0.07580%)
            // examples: « would »,  « wouldn't »
            tap_code(KC_O);
            tap_code(KC_U);
            tap_code(KC_L);
            tap_code(KC_D);
            last_summoned_keycode = KC_D;
            break;

        case KC_Q:
            // rationale: avoid SKB and SFB.
            // ngram: « qq » (0.01282%)
            // examples: « gqq » (format current line), « qqun »,  « qqch »,  « qqs »
            tap_code(KC_Q);
            last_summoned_keycode = KC_Q;
            break;

        case KC_U:
            switch (prev_keycode(1)) {
                case KC_H:
                    // examples: « thumb »,  « human »,  « humain », « thumbnails »
                    /*
                     * The default rule would have produced « hu⏎ » which is not very helpful.
                     */
                    tap_code(KC_M);
                    last_summoned_keycode = KC_M;
                    break;

                default:
                    // rationale: avoid SFS.
                    // examples: « but »,  « put »,  « custom »,  « input »,  « such »,  « dessus »
                    summon_same_finger_home_key(prev_keypos(1));
                    break;
            }
            break;

        case KC_V:
            // rationale: avoid SKB and SFS.
            // ngram: Ctrl+(Shift+)V⏎
            // examples: « ␣<paste>⏎ » with HOMERET held as Ctrl: tapping
            // HOMERET again would be a SKB, and MAGIC_L would be a left thumb
            // SFS after the space.
            tap_code(KC_ENTER);
            last_summoned_keycode = KC_ENTER;
            break;

        case KC_X:
            // rationale: avoid SKB and SFB.
            // ngram: « xx » (0.02115%)
            // examples: « xx » (delete 2 chars in Vim), « xxd »,  « xxx_ENABLE »
            /*
             * « xr » (0.00070%) < « xx » (0.02115%)
             */
            tap_code(KC_X);
            last_summoned_keycode = KC_X;
            break;

        case KC_Y:
            // rationale: avoid SFB.
            // ngram: « ying » (0.00561%)
            // examples: « annoying »,  « saying »,  « buying »
            /*
             * « yi » is almost always followed by « ng » (« ying » makes up 0.68375%
             * of all tetragrams starting with « yi »). Exceptions include
             * « yikes » (0.04580%), « yield » (0.02181%) and « yank inner » Vim
             * commands (0.24863%) like « yiw ».
             */
            tap_code(KC_I);
            tap_code(KC_N);
            tap_code(KC_G);
            last_summoned_keycode = KC_G;
            break;

        case KC_Z:
            // rationale: avoid SFB.
            // ngram: « zb » (0.00012%)
            // examples: « zb » (reposition current line at bottom of the window, see :help scroll-cursor)
            /*
             * The frequency of the bigram might look abysmally small but
             * that's because I never used vim folds before my job. Obviously,
             * I cannot run a key logger on my work computer without raising
             * alarms in the IT department so I cannot gather more
             * representative figures.
             */
            tap_code(KC_B);
            last_summoned_keycode = KC_B;
            break;

        case KC_DOT:
            // rationale: avoid ring-pinky LSB.
            // ngram: « ./ » (0.04388%)
            // examples: « ./program »,  « ./hid_listen »,  « require('./config.json'); »
            tap_code(KC_SLASH);
            last_summoned_keycode = KC_SLASH;
            break;

        case KC_QUOTE:
        {
            // rationale: typing reduction.
            // ngram: « '<paste>' » or « "<paste>" »
            // examples: « git commit -m '<paste>' »,  « grep "<paste>" »
            /*
             * Replaces « 'h » (0.00944%), which was only there to avoid a SFB.
             * Shift + KC_QUOTE types « " », so close with the same quote.
             */
            const uint16_t quote = prev_mods[0] & MOD_MASK_SHIFT ? KC_DOUBLE_QUOTE : KC_QUOTE;
            tap_code16(PASTE);
            tap_code16_delay(quote, DEAD_KEY_TAP_DELAY);
            if (base_dead_keys) {
                tap_code_delay(KC_SPACE, DEAD_KEY_TAP_DELAY);
            }
            last_summoned_keycode = quote;
            break;
        }

        case KC_ESC:
            // rationale: avoid SFS and reduce typing.
            // ngram: « ⎋:q⏎ »
            tap_code16(KC_COLON);
            tap_code(KC_Q);
            tap_code(KC_ENTER);
            last_summoned_keycode = KC_ENTER;
            break;

        case KC_SPACE:
            // rationale: typing reduction.
            // ngram: « ␣the » (0.27805%)
            // examples: « in the », « of the », « with the »,  « and then »
            tap_code(KC_T);
            tap_code(KC_H);
            tap_code(KC_E);
            last_summoned_keycode = KC_E;
            break;

        case QK_REP:
            switch (penultimate_keycode) {
                case KC_O:
                    // rationale: avoid LSB.
                    // ngram: « o↻k » (0.01618%)
                    // examples: « look »,  « looks »,  « took »,  « notebook »,  « hook »
                    /*
                     * « o↻er » (0.00000%) < « o↻k » (0.01618%)
                     */
                    tap_code(KC_K);
                    last_summoned_keycode = KC_K;
                    break;

                case KC_DOT:
                    // rationale: avoid ring-pinky LSS.
                    // ngram: « ../ » (TODO%)
                    // examples: « cd ../ », « ../my_script.sh », « cp ../out.xml ../before.xml »
                    tap_code(KC_SLASH);
                    last_summoned_keycode = KC_SLASH;
                    break;

                default:
                    // rationale: avoid SFS.
                    // ngram: « ↻er » (TODO%)
                    // examples: « different »,  « better »,  « passer »,  « aller »,  « letter »
                    tap_code(KC_E);
                    tap_code(KC_R);
                    last_summoned_keycode = KC_R;
                    break;
            }
            break;

        case MAGIC_R:
            // rationale: typing reduction and consistency.
            // ngram: « ␣the » (TODO%)
            // examples: « git commit the », « :find the »,
            switch (last_summoned_keycode) {
                case KC_SPACE:
                    tap_code(KC_T);
                    tap_code(KC_H);
                    tap_code(KC_E);
                    last_summoned_keycode = KC_SPACE;
                    break;

                default:
                    tap_code(KC_E);
                    last_summoned_keycode = KC_E;
                    break;
            }
            break;

        case MAGIC_L:
            // rationale: avoid SFB.
            // ngram: « _<MAGIC_L>␣ », « __<MAGIC_L>␣ »
            /*
             * the main reason why there may seem to be more magic rules on the
             * right hand is that MAGIC_R does not cause SFBs with KC_SPACE
             * whereas MAGIC_L has a nasty tendency to trade a non-thumb SFB or
             * SFS by a left thumb SFB or SFS if the sequence ends with a space
             * (almost) directly after. This magic rule helps to at least
             * alleviate the « <MAGIC_L>␣ » SFB. The « <MAGIC_L>_␣ » SFS cannot be
             * bypassed though.
             */
            switch (last_summoned_keycode) {
                case KC_SPACE:
                    if (prev_keycode(1) == KC_G && has_summoned_git) {
                        // After « git␣ » only, not after « gs␣ ».
                        // Avoid the KC_G MAGIC_L KC_C SFS.
                        // ngram: « commit␣ »
                        tap_code(KC_C);
                        tap_code(KC_O);
                        tap_code(KC_M);
                        tap_code(KC_M);
                        tap_code(KC_I);
                        tap_code(KC_T);
                        tap_code(KC_SPACE);
                        last_summoned_keycode = KC_SPACE;
                    } else {
                        // e.g., KC_T MAGIC_L MAGIC_R for "I creaTED THE ",
                        // KC_G MAGIC_L MAGIC_R for "brinGS THE ".
                        tap_code(KC_T);
                        tap_code(KC_H);
                        tap_code(KC_E);
                        last_summoned_keycode = KC_E;
                    }
                    break;
                default:
                    tap_code(KC_SPACE);
                    last_summoned_keycode = KC_SPACE;
                    break;
            }
            break;

        default:
            summon_same_finger_home_key(prev_keypos(0));
            break;

    }
}
