
#include <signal.h>
#include <sys/time.h>
#include "../include/MySimpleComputer.h"
#include "../include/myReadKey.h"
#include "../include/myInterputs.h"
#include "../include/myCache.h"
int halt_flag = 0;

void IRC(int signum);

int ALU(int command, int operand, int in_cache)
{
    int mem_value, accum_value, val;
    processing = 1;
    sc_memoryGet(operand, &mem_value);
    sc_accumulatorGet(&accum_value);

    switch (command)
    {
    // ADD
    case 0x1E:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        sc_accumulatorSet(accum_value + mem_value);
        break;

    // SUB
    case 0x1F:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        sc_accumulatorSet(accum_value - mem_value);
        break;

    // DIVIDE
    case 0x20:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        if (mem_value == 0)
        {
            sc_regSet(Z, 1);
            sc_accumulatorSet(0x7FFF);
        }
        else
            sc_accumulatorSet(accum_value / mem_value);
        break;

    // JZ
    case 0x2A:
        interputs_counter = 2;
        if (accum_value == 0)
            sc_icounterSet(operand - 1);
        break;

    // HALT
    case 0x2B:
        halt_flag = 1;
        break;

    // JNP
    case 0x3B:
        interputs_counter = 2;
        if (accum_value & 1) // проверка на нечетность
            sc_icounterSet(operand);
        break;

    // CHL
    case 0x3C:
        interputs_counter = 2;
        sc_accumulatorSet(mem_value << 1); // логический сдвиг влево
        break;

    // LOAD
    case 0x14:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        sc_accumulatorSet(memory[operand]);
        break;

    // JNS
    case 0x37:
        interputs_counter = 2;
        sc_accumulatorGet(&val);
        if (val > 0)
            sc_icounterSet(operand);
        break;

    // MUL
    case 0x21:
        interputs_counter = 2;
        sc_accumulatorGet(&val);
        sc_accumulatorSet(val * memory[operand]);
        break;

    // STORE
    case 0x15:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        memory[operand] = accumulator;
        break;

    // JUMP
    case 0x28:
        interputs_counter = 2;
        sc_icounterSet(operand);
        break;

    // NOT (0x33) - битовая инверсия аккумулятора с сохранением в память
    case 0x33:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;

        // Инвертируем биты аккумулятора
        val = ~accum_value;

        // Сохраняем результат в указанную ячейку памяти
        sc_memorySet(operand, val);

        // Обновляем аккумулятор
        sc_accumulatorSet(val);
        break;

    // AND (0x34) - битовое И между аккумулятором и ячейкой памяти
    case 0x34:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;

        // Выполняем побитовое И
        val = accum_value & mem_value;

        // Обновляем аккумулятор
        sc_accumulatorSet(val);
        break;

    // READ
    case 0x0A:
        if (in_cache)
            interputs_counter = 1;
        else
            interputs_counter = 10;
        char ch;
        char buffer[6] = {'\0'};
        int i = 0;
        int res;
        int x = 25, y = 30;

        mt_gotoXY(y, x);
        printf("Введите значение, которое Вы хотите записать по адресу %d: ", operand);
        mt_gotoXY(++y, x);
        while (1)
        {
            enum KEYS ch;

            rk_readkey(&ch);

            if (ch == KEYS_NAME[KEY_ESC])
                break;

            if (ch >= KEYS_NAME[KEY_0] && ch <= KEYS_NAME[KEY_9])
            {
                rk_mytermregime(1, 50, 1, 1, 1);
                buffer[i++] = ch;
                printf("%c", ch);
                mt_gotoXY(y, ++x);
            }

            if (ch == KEYS_NAME[KEY_BACKSPACE])
            {
                rk_mytermregime(1, 50, 1, 1, 1);
                buffer[--i] = '\0';
                printf(" ");
                mt_gotoXY(y, --x);
            }

            if (ch == KEYS_NAME[KEY_ENTER])
            {
                res = rk_string_dec_to_dec(buffer);
                memory[operand] = res;
                break;
            }
        }
        rk_mytermregime(1, 50, 1, 0, 1);
        break;

    case 0x0B:
        sc_memoryGet(operand, &val);
        mt_gotoXY(33, 30);
        if (val & (1 << 14))
            printf("-%04x", val);
        else
            printf("+%04x", val);
        break;
    }

    return 0;
}

void CU()
{
    int sign, command, operand, instruction_counter, instruction;

    sc_icounterGet(&instruction_counter);

    if (sc_memoryGet(instruction_counter, &instruction) == 0 &&
        sc_commandDecode(instruction, &sign, &command, &operand) == 0 && interputs_counter == 0)
    {
        if (sc_commandValidate(command))
        {
            // sc_addIOEntry(instruction_counter, '>', instruction);
            if (value_in_cache(instruction_counter))
                ALU(command, operand, 1);
            else
            {
                ALU(command, operand, 0);
                int index = rand() % 5;
                cache[index] = sc_get_line(command_counter / 10);
                sc_TermUpdate();
            }
        }

        else
        {
            sc_addIOEntry(instruction_counter, '>', instruction);
            command_counter++;
        }
    }
}

void IRC(int signum)
{
    if (signum == SIGALRM)
    {
        int flag_T;
        sc_regGet(T, &flag_T);

        if (halt_flag)
        {
            command_counter = 0;
            accumulator = 0;
            sc_regInit();
            sc_regSet(T, 1);
            interputs_counter = 0;
            interactive_mode = 1;
            force_step = 0;
            sc_TermUpdate();
            return;
        }

        if (flag_T && !force_step)
            return;

        force_step = 0;

        if (interputs_counter > 0)
        {
            interputs_counter--;
            sc_TermUpdate();
            return;
        }

        if (processing && interputs_counter == 0)
        {
            command_counter++;
            processing = 0;
        }

        CU();
    }
    sc_TermUpdate();
}

void setup_timer()
{
    signal(SIGALRM, IRC);

    struct itimerval timer;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 500000;
    timer.it_value = timer.it_interval;

    setitimer(ITIMER_REAL, &timer, NULL);
}

void disable_timer()
{
    struct itimerval timer = {0};
    setitimer(ITIMER_REAL, &timer, NULL);
}