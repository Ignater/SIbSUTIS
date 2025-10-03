#include "../include/MySimpleComputer.h"
#include "../include/myTerm.h"
#include "../include/myBigChars.h"

void sc_printBigCell(){
    bc_box(7, 73, 11, 42, WHITE, BLACK, "BigCell", RED, BLACK);
    int value;
    int sign, command, operand;

    sc_memoryGet(command_counter, &value);
    sc_commandDecode(value, &sign, &command, &operand);

    int mask = 0xf;

    int result = 0;

    result |= command << 8;
    result |= operand;

    int tmp = 0;
    for(int i = 1; i <= 4; ++i){
        tmp = result & (mask << (4 * (i - 1)));
        tmp = tmp >> (4 * (i -1));
        bc_printbigchar(big_char[tmp], 8, 74 + ((5 - i) * 8), WHITE, BLACK);
    }

    if(sign)
        bc_printbigchar(big_char[16], 8, 74, WHITE, BLACK);
    else
        bc_printbigchar(big_char[17], 8, 74, WHITE, BLACK);
    fflush(stdout);
    return_table();
}