#include "../include/myTerm.h"
#include "../include/myBigChars.h"

void sc_printInfo(){

    bc_box(18, 84, 8, 31, WHITE, BLACK, "INFO", GREEN, BLACK);

    mt_setbgcolor(BLACK);
    mt_setfgcolor(WHITE);
    
    mt_gotoXY(19, 85);

    printf("l - load  s - save  i - reset");

    mt_gotoXY(20, 85);

    printf("r - run  t - step");

    mt_gotoXY(21, 85);

    printf("ESC - exit");

    mt_gotoXY(22, 85);

    printf("F5 - accumulator");

    mt_gotoXY(23, 85);

    printf("F6 - instruction counter");

    mt_gotoXY(24, 85);

    printf("O - IN-OUT блок");
}