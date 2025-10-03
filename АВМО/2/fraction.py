import math
import sys


class Fraction:
    """
    Класс, реализующий дроби
    """
    __slots__ = ('_numerator', '_denominator')

    def __init__(self, numerator=0, denominator=1):
        if type(numerator) is not int or type(denominator) is not int:
            raise TypeError(
                'Fraction(%s, %s) - the numerator and denominator values must be integers' % (numerator, denominator))
        if denominator == 0:
            raise ZeroDivisionError('Fraction(%s, 0)' % numerator)
        g = math.gcd(numerator, denominator)
        if denominator < 0:
            g = -g
        numerator //= g
        denominator //= g
        self._numerator = numerator
        self._denominator = denominator

    def __add__(self, other):
        """Сумма 2-х дробей"""
        if isinstance(other, Fraction):
            return Fraction(self._numerator * other._denominator + other._numerator * self._denominator,
                            self._denominator * other._denominator)
        return NotImplemented

    def __sub__(self, other):
        """Разность 2-х дробей"""
        if isinstance(other, Fraction):
            return Fraction(self._numerator * other._denominator - other._numerator * self._denominator,
                            self._denominator * other._denominator)
        return NotImplemented

    def __mul__(self, other):
        """Произведение 2-х дробей"""
        if isinstance(other, Fraction):
            return Fraction(self._numerator * other._numerator,
                            self._denominator * other._denominator)
        return NotImplemented

    def __truediv__(self, other):
        """Частное 2-х дробей"""
        if isinstance(other, Fraction):
            return Fraction(self._numerator * other._denominator,
                            self._denominator * other._numerator)
        return NotImplemented

    def __lt__(self, other):
        """x < y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator < other._numerator * self._denominator
        return NotImplemented

    def __le__(self, other):
        """x <= y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator <= other._numerator * self._denominator
        return NotImplemented

    def __eq__(self, other):
        """x == y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator == other._numerator * self._denominator
        return NotImplemented

    def __ne__(self, other):
        """x != y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator != other._numerator * self._denominator
        return NotImplemented

    def __gt__(self, other):
        """x > y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator > other._numerator * self._denominator
        return NotImplemented

    def __ge__(self, other):
        """x >= y"""
        if isinstance(other, Fraction):
            return self._numerator * other._denominator >= other._numerator * self._denominator
        return NotImplemented

    def __repr__(self):
        if self._denominator == 1:
            return 'Fraction(%s)' % self._numerator
        else:
            return 'Fraction(%s, %s)' % (self._numerator, self._denominator)

    def __str__(self):
        if self._denominator == 1:
            return str(self._numerator)
        else:
            return '%s/%s' % (self._numerator, self._denominator)

    def abs(self):
        return Fraction(abs(self._numerator), abs(self._denominator))


def read_file(file_name):
    # Открываем файл для чтения
    with open(file_name, 'r') as file:
        # Считываем все строки из файла
        lines = file.readlines()

    # Разбиваем каждую строку на отдельные элементы
    lines = [line.strip().split() for line in lines]

    # Первая строка записывается в отдельный массив
    Z = lines[0]

    # Остальные строки записываются в отдельный массив
    main = lines[1:]

    return Z, main


def print_start_info(Z, main):
    Z = [f" +{item}X{index + 1}" if int(item) > 0 else f" {item}X{index + 1}" for index, item in enumerate(Z)]
    equation = "".join(Z)
    print("Z =", equation, "-> max")

    equation_strings = []
    for row in main:
        equation_strings.append("{")
        for index, item in enumerate(row):
            if index < len(row) - 1:
                if int(item) > 0:
                    equation_string = f" +{item}X{index + 1}"
                else:
                    equation_string = f" {item}X{index + 1}"
            elif index == len(row) - 1:
                equation_string += f" = {item}"
            equation_strings.append(equation_string)
        equation_strings.append("\n")
    equation = "".join(equation_strings)
    print(equation)

    for row in main:
        if int(row[-1]) < 0:
            print('\n')
            print("--------------------------------------------------------------------Ответ-------------"
                  "-------------------------------------------------------")
            print("Коэффициенты правой части должны быть неотрицательны.")
            sys.exit()

    print("Начальная матрица:")
    print_matrix(main)


def print_matrix(matrix):
    max_element_length = max(len(str(element)) for row in matrix for element in row)  # Находим максимальную длину элемента в матрице
    for row in matrix:
        formatted_row = [str(element).ljust(max_element_length + 1) for element in row]
        print("[", " ".join(formatted_row), "]")


def print_matrix_with_borders(matrix, ind_matr):
    num_rows = len(matrix)
    num_columns = len(matrix[0])
    print(f" б.п |", end="")
    for i in range(num_columns):
        if i == 0:
            print(f" {f'1':>10}   |", end="")
        else:
            print(f" {f'X{i}':>10}   |", end="")
    print()

    print("-----+" + "--------------+" * (num_columns))

    # Выводим основное содержимое матрицы
    for i in range(num_rows):
        if i == num_rows - 1:
            print(f"  M  |", end="")
        elif i == num_rows - 2:
            print(f"  Z  |", end="")
        elif i < num_rows - 2:
            print(f"  X{(str(ind_matr[i]))} |", end="")
        for j in range(num_columns):
            print(f" {str(matrix[i][j]):>10}   |", end="")
        print()
        if i < num_rows - 1:
            print("-----+" + "--------------+" * (num_columns))


def copy_matrix(source, destination):
    if len(source) != len(destination) or len(source[0]) != len(destination[0]):
        return False  # Матрицы имеют разные размеры

    for i in range(len(source)):
        for j in range(len(source[0])):
            destination[i][j] = source[i][j]

    return True


def print_X(matrix):
    for element in matrix:
        string = 'X' + str(element + 1)
        print(string)


def add_fictitious_bases(matrix):
    n = len(matrix)  # Получаем количество строк в матрице
    m = len(matrix[0])  # Получаем количество столбцов в матрице
    ind_col = []  # Создаем пустой список для хранения индексов добавленных столбцов
    for i in range(n):
        # Создаем строку единичной матрицы
        identity_row = [0] * n
        identity_row[i] = 1
        # Вставляем строку единичной матрицы перед последним столбцом в текущей строке матрицы
        matrix[i] = matrix[i][:m - 1] + identity_row + [matrix[i][-1]]
        # Добавляем индекс столбца, куда добавлена единичная матрица, в список
        ind_col.append(i + m - 1)

    return ind_col, matrix


def make_one_matrix(Z, main, ind_bases):
    M = []

    #Домножаем Z на -1
    for i in range(len(Z)):
        Z[i] = -int(Z[i])

    #Вычисляем недостающее количество нулей и Добавляем недостающие нули в начало списка Z
    missing_zeros = len(main[0]) - len(Z)
    Z = Z + [0] * missing_zeros

    #Строка М
    for i in range(len(main[0])):
        if i in ind_bases:
            M.append(0)
        else:
            sum_column = sum(int(main[j][i]) for j in range(len(main)))
            M.append(sum_column * (-1))

    matrix.append(Z)
    matrix.append(M)

    #Последний столбец в начало main
    for i in range(len(main)):
        # Извлекаем последний элемент (столбец) и удаляем его из строки
        last_element = matrix[i].pop()
        # Вставляем извлеченный столбец в начало строки
        matrix[i].insert(0, last_element)

    # Преобразовываем каждый элемент матрицы в объект Fraction
    for i in range(len(matrix)):
        matrix[i] = [Fraction(int(x)) for x in matrix[i]]

    return matrix


def simplex_method(matrix, i, j):
    m = len(matrix)
    n = len(matrix[0])

    pivot = matrix[i][j]
    print("Опорный элемент =", pivot)
    for k in range(n):
        matrix[i][k] /= pivot

    for l in range(m):
        if l != i:
            multiplier = matrix[l][j]
            for k in range(n):
                matrix[l][k] -= multiplier * matrix[i][k]

    return matrix


def find_min_in_M(matrix, row, ind_bases):
    col_with_min = 0
    min_element = Fraction(10000, 1)

    razn = -len(ind_bases)
    if row == -1:
        # M строка
        for col_index, element in enumerate(matrix[-1][1:razn], start=1):# Начиная со второго элемента в последней строке
            if element < min_element:
                if element == min_element:
                    continue
                min_element = element
                col_with_min = col_index
        print("Мин. М = ", min_element)

    if row == -2:
        # Z строка
        for col_index, element in enumerate(matrix[-2][1:razn], start=1):
            if element < min_element:
                if element == min_element:
                    continue
                min_element = element
                col_with_min = col_index
        print("Мин. Z = ", min_element)

    if all(matrix[i][col_with_min] <= Fraction(0) for i in range(len(matrix)-2)):
        print("--------------------------------------------------------------------Ответ-------------"
              "-------------------------------------------------------")
        print(f"В столбце X{col_with_min} все элементы отрицательны или равны 0. Пространство допустимых решений "
              f"неограниченно. Решения не существует.")
        sys.exit()


    return col_with_min


def find_CO_and_index(matrix, col_index):
    min_CO = None
    min_row_index = None
    print("CO:")
    for row_index in range(len(matrix) - 2):  # Идем до предпредпоследней строки (-2 снизу)
        numerator = matrix[row_index][0]  # Элемент первого столбца
        denominator = matrix[row_index][col_index]  # Элемент столбца с заданным индексом

        if numerator._numerator < 0 or denominator._numerator <= 0:
            continue  # Пропускаем отрицательные или нулевые числители

        CO = numerator / denominator
        print(f"{numerator}:{denominator} = {CO}")
        if min_CO is None or CO < min_CO:
            min_CO = CO
            min_row_index = row_index
    print("Мин. CO =", min_CO)

    return min_row_index


def swap_ind(ind_matr, row, col):
    for i in range(len(ind_matr)):
        if i == row:
            ind_matr[i] = col
    return ind_matr


def calculate_Z(matrix, ind_bases, Z):
    for i in range(len(Z)):
        Z[i] = int(Z[i])

    values = [0] * (len(matrix[0]))

    for i, ind in enumerate(ind_bases):
        values[ind - 1] = int(str(matrix[i][0]))
    total = 0
    for i in range(len(Z)):
        total = Z[i] * values[i] + total

    return total


def insert_x_in_array(matrix, ind_bases):
    new_array = []

    for index in range(len(matrix[0]) - len(ind_bases) - 1):
        index = index + 1
        if index in ind_bases:
            i = ind_bases.index(index)
            new_array.append(int(str(matrix[i][0])))
        else:
            new_array.append(0)
    return new_array


def count_zeros_in_range(matrix, ind_bases, row):
    count = 0
    for i in range(1, len(matrix[0]) - len(ind_bases)):
        if matrix[row][i] == Fraction(0):
            count += 1
    return count


def find_special_column(matrix, ind_bases):
    Z_row = matrix[-2]
    for col in range(1, len(matrix[0]) - len(ind_bases)):
        if col not in ind_bases:
            if int(str(Z_row[col])) == 0:
                print(f"\nБесконечное множество решений.\nВыбран столбец X{col}")
                return col
    return -1



if __name__ == '__main__':
    Z, main = read_file("input.txt")
    print_start_info(Z, main)

    ind_bases, matrix = add_fictitious_bases(main)
    print("Матрица с искусствеными базисами:")
    print_matrix(matrix)
    print("Базисы:")
    print_X(ind_bases)

    start_matrix = make_one_matrix(Z, main, ind_bases)
    for i in range(len(ind_bases)):
        ind_bases[i] += 1
    start_ind_bases = list(ind_bases)


    i = 0
    count_of_swap = len(ind_bases)
    c = 0
    flag = False
    while(i < 10):
        i += 1
        print('\n')
        print(f"Таблица #{i}")
        print_matrix_with_borders(start_matrix, ind_bases)

        M_row = start_matrix[-1]
        Z_row = start_matrix[-2]
        if all(M_row[i] == Fraction() for i in range(len(M_row)) if i not in start_ind_bases):
            if not flag:
                flag = True
                print("Строка M вычеркнута.")
            if all(Z_row[i] >= Fraction() for i in range(1, len(M_row)) if i not in start_ind_bases):
                # Z_fun = calculate_Z(start_matrix, ind_bases, Z)
                Z_fun = int(str(start_matrix[-2][0]))

                x_arr = insert_x_in_array(start_matrix, ind_bases)

                otvet = f"Z({''.join(str(x) + ', ' for x in x_arr)[:-2]}) = {Z_fun}\n"
                if count_zeros_in_range(start_matrix, ind_bases, -2) == len(ind_bases) + 1:
                    Z_col = find_special_column(start_matrix, ind_bases)
                    min_CO_row = find_CO_and_index(start_matrix, Z_col)
                    start_matrix = simplex_method(start_matrix, min_CO_row, Z_col)
                    ind_bases = swap_ind(ind_bases, min_CO_row, Z_col)

                    i += 1
                    print('\n')
                    print(f"Таблица #{i}")
                    print_matrix_with_borders(start_matrix, ind_bases)

                    print('\n')
                    print("--------------------------------------------------------------------Ответ-------------"
                          "-------------------------------------------------------")
                    Z_fun = int(str(start_matrix[-2][0]))
                    x_arr = insert_x_in_array(start_matrix, ind_bases)

                    otvet = otvet + f"Z({''.join(str(x) + ', ' for x in x_arr)[:-2]}) = {Z_fun}\n"

                    print(otvet)

                else:
                    print('\n')
                    print("--------------------------------------------------------------------Ответ-------------"
                          "-------------------------------------------------------")
                    print("Решение оптимально.")
                    print(otvet)

                sys.exit()
            else:
                min_Z_col = find_min_in_M(start_matrix, -2, start_ind_bases)
                min_CO_row = find_CO_and_index(start_matrix, min_Z_col)
                start_matrix = simplex_method(start_matrix, min_CO_row, min_Z_col)
                ind_bases = swap_ind(ind_bases, min_CO_row, min_Z_col)
        else:
            min_M_col = find_min_in_M(start_matrix, -1, start_ind_bases)
            min_CO_row = find_CO_and_index(start_matrix, min_M_col)
            start_matrix = simplex_method(start_matrix, min_CO_row, min_M_col)
            ind_bases = swap_ind(ind_bases, min_CO_row, min_M_col)
            c += 1

        if c == count_of_swap and any(item in ind_bases for item in start_ind_bases):
            i += 1
            print('\n')
            print(f"Таблица #{i}")
            print_matrix_with_borders(start_matrix, ind_bases)
            print('\n')
            print("--------------------------------------------------------------------Ответ-------------"
                  "-------------------------------------------------------")
            print("Так как в оптимальном решении присутствуют искусственные переменные, то задача не имеет "
                  "допустимого решения. Система ограничений не совместна.")
            # for i in range(len(start_matrix) - 2):
            #     print(f"X{ind_bases[i]} = {start_matrix[i][0]}")
            sys.exit()

