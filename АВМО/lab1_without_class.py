def get_matrix():
    file = open("files/lab1/matrix.txt")
    data = file.readlines()
    file.close()
    matrix = []

    for line in data:
        matrix_line = []
        index = 0

        for i, elem in enumerate(line):
            if elem == " ":
                matrix_line.append(int(line[index:i]))
                index = i + 1

        matrix_line.append(int(line[index:]))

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

def get_simple_fraction(fraction):
    if fraction == 0:
        return " 0"

    numerator = 1
    denominator = 1
    simple_fraction = 1

    while abs(simple_fraction - abs(fraction)) > 0.0001:
        if simple_fraction > abs(fraction):
            denominator += 1

        else:
            numerator += 1

        simple_fraction = numerator / denominator

    result = str(numerator)

    result = (" ", "-")[fraction < 0] + result

    if denominator != 1:
        result += f"/{denominator}"

    return result

def print_matrix(matrix):
    for i in range(len(matrix)):
        for j in range(len(matrix[0])):
            simple_fraction = get_simple_fraction(matrix[i][j])
            print(f"{simple_fraction:13} ", end = "")

        print()

    print()

def check_error(matrix):
    template1 = [0] * len(matrix[0])
    template2 = [0] * len(matrix[0])

    for elem in matrix:
        if elem == template1:
            print("Система имеет бесконечное множество решений")
            print_system(matrix)
            exit()

        template2[-1] = elem[-1]

        if elem == template2:
            print("Система не имеет решений")
            exit()

def print_system(matrix):
    if len(matrix) == len(matrix[0]) - 1:
        for i in range(len(matrix)):
            if matrix[i][i] == 0:
                continue

            print(f"x{i + 1} = {get_simple_fraction(matrix[i][len(matrix[i])-1])}")

    else:
        for i in range(len(matrix)):
            if matrix[i][i] == 0:
                continue

            print(f"x{i + 1} = {get_simple_fraction(matrix[i][len(matrix[i])-1])}", end = "")

            for j in range(len(matrix[i]) - 1):
                if matrix[i][j] == 0 or i == j:
                    continue

                print(f" - ({get_simple_fraction(matrix[i][j])})x{j + 1}", end = "")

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
        print_matrix(matrix)
        return True

    return False

def lab1(matrix):
    print_matrix(matrix)

    for i in range(len(matrix)):
        old_matrix = copy_matrix(matrix)

        if matrix[i][i] == 0:
            continue

        for j in matrix_range(len(matrix), i):

            for k in matrix_range(len(matrix[0]), i):
                if k < i:
                    continue

                if i == j == k:
                    if shift_max(matrix, i):
                        old_matrix = copy_matrix(matrix)

                    number = 1 / matrix[j][k]
                    matrix[j][k] = 1

                elif i == j:
                    matrix[j][k] *= number

                elif i == k:
                    matrix[j][k] = 0

                else:
                    matrix[j][k] -= old_matrix[i][k] * old_matrix[j][i] * number

                    if abs(matrix[j][k]) < 0.000000001:
                        matrix[j][k] = 0

        print_matrix(matrix)

    check_error(matrix)
    print_system(matrix)

matrix = get_matrix()
lab1(matrix)