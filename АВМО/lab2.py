import math
import itertools


class Fraction:
    def __init__(self, numerator = 0, denominator = 1):
        gcd = math.gcd(numerator, denominator)

        if denominator < 0:
            gcd = -gcd

        numerator //= gcd
        denominator //= gcd
        self.numerator = numerator
        self.denominator = denominator

    def __add__(self, other):
        return Fraction(self.numerator * other.denominator + other.numerator * self.denominator, self.denominator * other.denominator)

    def __sub__(self, other):
        return Fraction(self.numerator * other.denominator - other.numerator * self.denominator, self.denominator * other.denominator)

    def __mul__(self, other):
        return Fraction(self.numerator * other.numerator, self.denominator * other.denominator)

    def __truediv__(self, other):
        return Fraction(self.numerator * other.denominator, self.denominator * other.numerator)

    def __lt__(self, other):
        """x < y"""
        return self.numerator * other.denominator < other.numerator * self.denominator

    def __le__(self, other):
        """x <= y"""
        return self.numerator * other.denominator <= other.numerator * self.denominator

    def __eq__(self, other):
        """x == y"""
        return self.numerator * other.denominator == other.numerator * self.denominator

    def __ne__(self, other):
        """x != y"""
        return self.numerator * other.denominator != other.numerator * self.denominator

    def __gt__(self, other):
        """x > y"""
        return self.numerator * other.denominator > other.numerator * self.denominator

    def __ge__(self, other):
        """x >= y"""
        return self.numerator * other.denominator >= other.numerator * self.denominator

    def __str__(self):
        if self.denominator == 1:
            return str(self.numerator)

        else:
            return f"{self.numerator}/{self.denominator}"

    def __abs__(self):
        return Fraction(abs(self.numerator), abs(self.denominator))


def get_matrix():
    file = open("files/lab2/matrix.txt")
    data = file.readlines()
    file.close()
    matrix = []

    for line in data:
        matrix_line = []
        index = 0

        for i, elem in enumerate(line):
            if elem == " ":
                matrix_line.append(Fraction(int(line[index:i])))
                index = i + 1

        matrix_line.append(Fraction(int(line[index:])))
        matrix.append(matrix_line)

    return matrix

def matrix_range(number, index):
    massive = [index]

    for elem in range(number):
        if elem != index:
            massive.append(elem)

    return massive

def copy_matrix(matrix):
    new_matrix = []

    for elem in matrix:
        new_matrix.append(elem.copy())

    return new_matrix

def print_matrix(matrix):
    for i in range(len(matrix)):
        for j in range(len(matrix[0])):
            print(f"{str(matrix[i][j]):18}", end = "")

        print()

    print()

def shift_columns(matrix, index1, index2):
    for i in range(len(matrix)):
        matrix[i][index1], matrix[i][index2] = matrix[i][index2], matrix[i][index1]

def get_changed_matrix(matrix, indexes):
    new_matrix = copy_matrix(matrix)
    new_indexes = [None] * len(indexes)
    other_indexes = []

    for i in range(len(indexes)):
        count = 0

        for j in range(len(matrix)):
            if matrix[j][indexes[i]] == Fraction():
                count += 1

            else:
                index = j

        if count == len(matrix) - 1 and matrix[index][indexes[i]] == 1:
            new_indexes[index] = indexes[i]

        else:
            other_indexes.append(indexes[i])

    for i in range(len(other_indexes)):
        for j in range(len(new_indexes)):
            if new_indexes[j] is None:
                new_indexes[j] = other_indexes[i]
                break

    indexes = tuple(new_indexes)
    new_indexes = range(len(indexes))

    for i in range(len(indexes)):
        if indexes[i] != new_indexes[i]:
            shift_columns(new_matrix, indexes[i], new_indexes[i])

    return new_matrix

def print_basic_solution(matrix):
    print("\n\n\n")
    matrix_template = copy_matrix(matrix)

    for indexes in itertools.combinations([l for l in range(len(matrix[0]) - 1)], len(matrix)):
        matrix = get_changed_matrix(matrix_template, indexes)
        flag = False
        print_matrix(matrix_template)
        print_matrix(matrix)

        for i in range(len(matrix)):
            old_matrix = copy_matrix(matrix)

            if matrix[i][i] == Fraction():
                flag = True
                break

            for j in matrix_range(len(matrix), i):

                for k in matrix_range(len(matrix[0]), i):
                    if k < i:
                        continue

                    if i == j == k:
                        if shift_max(matrix, i):
                            old_matrix = copy_matrix(matrix)

                        if matrix[j][k] == Fraction():
                            continue

                        number = Fraction(1) / matrix[j][k]
                        matrix[j][k] = Fraction(1)

                    elif i == j:
                        matrix[j][k] *= number

                    elif i == k:
                        matrix[j][k] = Fraction()

                    else:
                        matrix[j][k] -= old_matrix[i][k] * old_matrix[j][i] * number

                        # if abs(matrix[j][k]) < Fraction(1, 1000000000):
                        #     matrix[j][k] = Fraction()

        print_matrix(matrix)

        if flag:
            for m in indexes:
                print(f"x{m + 1} ", end="")

            print("- не могут образовать базис")

        else:
            for i in range(len(matrix[0]) - 1):
                print(f"x{i + 1} = ", end = "")
                if i in indexes:
                    index = indexes.index(i)
                    print(matrix[index][-1])

                else:
                    print("0")

        print("\n\n\n")

def check_error(matrix):
    template1 = [0] * len(matrix[0])
    template2 = [0] * len(matrix[0])
    temp_matrix = copy_matrix(matrix)

    # i = 0
    # while len(matrix) > i:
    #
    #     i += 1
    #     print("Система имеет бесконечное множество решений")
    #     print_system(matrix)
    #     temp_matrix.remove(elem)
    #     print_matrix(matrix)
    #     print("--------------------")
    #     matrix = copy_matrix(temp_matrix)
    #     print_basic_solution(matrix)
    #     exit()

    flag = False

    for elem in matrix:
        if elem == template1:
            flag = True
            print("Система имеет бесконечное множество решений")
            print_system(matrix)
            temp_matrix.remove(elem)

        template2[-1] = elem[-1]

        if elem == template2:
            print("Система не имеет решений")

    if flag:
        matrix = copy_matrix(temp_matrix)
        print_basic_solution(matrix)
        exit()

def print_system(matrix):
    if len(matrix) == len(matrix[0]) - 1:
        for i in range(len(matrix)):
            if matrix[i][i] == Fraction():
                continue

            print(f"x{i + 1} = {matrix[i][len(matrix[i])-1]}")

    else:
        for i in range(len(matrix)):
            if matrix[i][i] == Fraction():
                continue

            print(f"x{i + 1} = {matrix[i][len(matrix[i])-1]}", end = "")

            for j in range(len(matrix[i]) - 1):
                if matrix[i][j] == Fraction() or i == j:
                    continue

                print(f" - ({matrix[i][j]})x{j + 1}", end = "")

            print()

def shift_lines(matrix, index, max_index):
    matrix[index], matrix[max_index] = matrix[max_index].copy(), matrix[index].copy()

def shift_max(matrix, index):
    max_number = matrix[0][index]
    max_index = index

    for i, elem in enumerate(matrix):
        if elem[index] > max_number and i >= index:
            max_number = elem[index]
            max_index = i

    if max_index != index:
        shift_lines(matrix, index, max_index)
        # print_matrix(matrix)
        return True

    return False

def lab1(matrix):
    print_matrix(matrix)

    for i in range(len(matrix)):
        old_matrix = copy_matrix(matrix)

        if matrix[i][i] == Fraction():
            continue

        for j in matrix_range(len(matrix), i):

            for k in matrix_range(len(matrix[0]), i):
                if k < i:
                    continue

                if i == j == k:
                    if shift_max(matrix, i):
                        old_matrix = copy_matrix(matrix)

                    if matrix[j][k] == Fraction():
                        continue

                    number = Fraction(1) / matrix[j][k]
                    matrix[j][k] = Fraction(1)

                elif i == j:
                    matrix[j][k] *= number

                elif i == k:
                    matrix[j][k] = Fraction()

                else:
                    matrix[j][k] -= old_matrix[i][k] * old_matrix[j][i] * number

        print_matrix(matrix)

    check_error(matrix)
    print_system(matrix)

matrix = get_matrix()
lab1(matrix)