#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100  // Максимальная длина строки в файле
#define MEMORY_SIZE 128      // Размер памяти (128 ячеек)

// Коды операций
typedef enum {
    CMD_READ = 10,    // Чтение
    CMD_WRITE = 11,   // Запись
    CMD_LOAD = 20,    // Загрузка
    CMD_STORE = 21,   // Сохранение
    CMD_ADD = 30,     // Сложение
    CMD_SUB = 31,     // Вычитание
    CMD_DIVIDE = 32,  // Деление
    CMD_MUL = 33,     // Умножение
    CMD_HALT = 43,    // Останов
    CMD_JNP = 59,     // Условный переход (если нечетное)
    CMD_CHL = 60,      // Логический сдвиг влево
    CMD_AND = 51,
    CMD_NOT = 52,
    CMD_JZ = 42,
    CMD_JUMP = 40
} CommandOpcode;

// Структура для записи в таблице символов
typedef struct {
    char label[20];  // Имя метки
    int address;     // Адрес метки
} SymbolEntry;

// Таблица символов
SymbolEntry symbolTable[100];  // Максимум 100 меток
int symbolCount = 0;           // Текущее количество меток

// Память целевой системы
int memory[MEMORY_SIZE];

// Функция добавления метки в таблицу символов
void addSymbol(const char* label, int address) {
    if (symbolCount < 100) {
        strncpy(symbolTable[symbolCount].label, label, 19);
        symbolTable[symbolCount].label[19] = '\0';  // Гарантируем завершение строки
        symbolTable[symbolCount].address = address;
        symbolCount++;
    }
}

// Функция поиска метки в таблице символов
int findSymbol(const char* label) {
    for (int i = 0; i < symbolCount; i++) {
        if (strcmp(symbolTable[i].label, label) == 0) {
            return symbolTable[i].address;
        }
    }
    return -1;  // Метка не найдена
}

// Функция преобразования мнемоники команды в числовой код
int parseCommand(const char* cmd) {
    if (strcmp(cmd, "READ") == 0) return CMD_READ;
    if (strcmp(cmd, "WRITE") == 0) return CMD_WRITE;
    if (strcmp(cmd, "LOAD") == 0) return CMD_LOAD;
    if (strcmp(cmd, "STORE") == 0) return CMD_STORE;
    if (strcmp(cmd, "ADD") == 0) return CMD_ADD;
    if (strcmp(cmd, "SUB") == 0) return CMD_SUB;
    if (strcmp(cmd, "DIVIDE") == 0) return CMD_DIVIDE;
    if (strcmp(cmd, "MUL") == 0) return CMD_MUL;
    if (strcmp(cmd, "HALT") == 0) return CMD_HALT;
    if (strcmp(cmd, "JNP") == 0) return CMD_JNP;
    if (strcmp(cmd, "CHL") == 0) return CMD_CHL;
    if (strcmp(cmd, "AND") == 0) return CMD_AND;
    if (strcmp(cmd, "NOT") == 0) return CMD_NOT;
    if (strcmp(cmd, "JZ") == 0) return CMD_JZ;
    if (strcmp(cmd, "JUMP") == 0) return CMD_JUMP;
    return -1;  // Неизвестная команда
}

// Функция обработки строки ассемблерного кода
int processLine(char* line, int* address) {
    char* token;
    char* rest = line;
    int lineAddress = -1;
    char command[20] = "";
    char operand[20] = "";
    
    // Пропускаем пустые строки
    if (strlen(line) == 0) return 0;
    
    // Разбираем адрес
    token = strtok_r(rest, " \t", &rest);
    if (token == NULL) return -1;
    
    lineAddress = atoi(token);
    if (lineAddress < 0 || lineAddress >= MEMORY_SIZE) {
        fprintf(stderr, "Ошибка: Неверный адрес %d\n", lineAddress);
        return -1;
    }
    *address = lineAddress;
    
    // Разбираем команду или метку
    token = strtok_r(rest, " \t", &rest);
    if (token == NULL) {
        fprintf(stderr, "Ошибка: Отсутствует команда по адресу %d\n", lineAddress);
        return -1;
    }
    
    // Проверяем, является ли токен меткой (оканчивается на ':')
    if (token[strlen(token)-1] == ':') {
        // Добавляем метку в таблицу символов
        char label[20];
        strncpy(label, token, strlen(token)-1);
        label[strlen(token)-1] = '\0';
        addSymbol(label, lineAddress);
        
        // Получаем следующий токен (должен быть командой)
        token = strtok_r(rest, " \t", &rest);
        if (token == NULL) {
            fprintf(stderr, "Ошибка: Отсутствует команда после метки по адресу %d\n", lineAddress);
            return -1;
        }
    }
    
    strncpy(command, token, 19);
    command[19] = '\0';
    
    // Проверяем команду присваивания (=)
    if (strcmp(command, "=")) {
        // Разбираем операнд
        token = strtok_r(rest, " \t;", &rest);
        if (token != NULL) {
            strncpy(operand, token, 19);
            operand[19] = '\0';
        }
    }
    
    // Обрабатываем команду
    if (strcmp(command, "=") == 0) {
        // Прямое присваивание значения
        token = strtok_r(rest, " \t;", &rest);
        if (token == NULL) {
            fprintf(stderr, "Ошибка: Отсутствует значение для = по адресу %d\n", lineAddress);
            return -1;
        }
        
        int value = atoi(token);
        memory[lineAddress] = value;
    } else {
        // Обычная команда
        int opcode = parseCommand(command);
        if (opcode == -1) {
            fprintf(stderr, "Ошибка: Неверная команда '%s' по адресу %d\n", command, lineAddress);
            return -1;
        }
        
        int operandValue = 0;
        if (strlen(operand) > 0) {
            // Проверяем, является ли операнд меткой
            if (isalpha(operand[0])) {
                operandValue = findSymbol(operand);
                if (operandValue == -1) {
                    fprintf(stderr, "Ошибка: Неопределенная метка '%s' по адресу %d\n", operand, lineAddress);
                    return -1;
                }
            } else {
                operandValue = atoi(operand);
                if (operandValue < 0 || operandValue >= MEMORY_SIZE) {
                    fprintf(stderr, "Ошибка: Неверный операнд %d по адресу %d\n", operandValue, lineAddress);
                    return -1;
                }
            }
        }
        
        // Кодируем команду (знак + код операции + операнд)
        memory[lineAddress] = (0 << 14) | (opcode << 7) | operandValue;
    }
    
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Использование: %s входной_файл.sa выходной_файл.o\n", argv[0]);
        return 1;
    }
    
    FILE* input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Ошибка открытия входного файла");
        return 1;
    }
    
    // Инициализируем память нулями
    for (int i = 0; i < MEMORY_SIZE; i++) {
        memory[i] = 0;
    }
    
    // Первый проход: обработка всех строк и построение таблицы символов
    char line[MAX_LINE_LENGTH];
    int lineNum = 0;
    int address = 0;
    
    while (fgets(line, MAX_LINE_LENGTH, input)) {
        lineNum++;
        
        // Удаляем комментарии
        char* comment = strchr(line, ';');
        if (comment) *comment = '\0';
        
        // Удаляем пробелы в конце строки
        char* end = line + strlen(line) - 1;
        while (end >= line && isspace(*end)) end--;
        *(end + 1) = '\0';
        
        char* start = line;
        while (*start && isspace(*start)) start++;
        
        // Пропускаем пустые строки
        if (strlen(start) == 0) continue;
        
        // Обрабатываем строку
        if (processLine(start, &address)) {
            fprintf(stderr, "Ошибка обработки строки %d\n", lineNum);
            fclose(input);
            return 1;
        }
    }
    
    fclose(input);
    
    // Второй проход
    
    // Записываем выходной файл
    FILE* output = fopen(argv[2], "wb");
    if (output == NULL) {
        perror("Ошибка открытия выходного файла");
        return 1;
    }
    
    // Записываем содержимое памяти
    if (fwrite(memory, sizeof(int), MEMORY_SIZE, output) != MEMORY_SIZE) {
        perror("Ошибка записи в выходной файл");
        fclose(output);
        return 1;
    }
    
    fclose(output);
    
    printf("Успешно трансформирован %s в %s\n", argv[1], argv[2]);
    return 0;
}