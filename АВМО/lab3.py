def get_data():
    file = open("data.txt")
    data = [list(map(int, elem.split())) for elem in file.read().split("\n")]
    file.close()
    line_sum = sum(data[-1])
    column_sum = sum(data[i][-1] for i in range(len(data)))

    if line_sum != column_sum:
        data.insert(-1, [0] * len(data[-1]))
        data[-2][-1] = line_sum - column_sum

    return data

def get_string_data():
    return [" ".join(list(map(str, elem))) for elem in data]

def get_new_data():
    new_data = []

    for i in range(len(data) - 1):
        new_data.append([])
        new_data[i] = [" "] * (len(data[i]) - 1)
        new_data[i].append([data[i][-1]])

    new_data.append([[data[-1][i]] for i in range(len(data[0]))])
    return new_data

def print_table():
    print("┌─────────────┬" + "─────" * (len(data[0]) - 2) + "────┬────────┐")
    print("│ Поставщики  │ Потребители" + " " * (5 * (len(data[0]) - 1) - 13) + "│ Запасы │")
    print(end = "│             ├" + "────┬" * (len(data[0]) - 2) + "────┤" + "        │\n│             │")

    for i in range(len(data[0]) - 1):
        print(end = f" B{i + 1} │")

    print("        │\n├─────────────┼" + "────┼" * (len(data[0]) - 1) + "────────┤")

    for i, line in enumerate(data):
        if i != len(data) - 1:
            print(end = f"│ A{i + 1}          │")

        else:
            print(end = "│ Потребности │")

        for j, elem in enumerate(line):
            if j != len(line) - 1:
                print(end = f" {elem:2} │")

            else:
                print(end = f" {elem:2}     │")

        if i != len(data) - 1:
            print("\n├─────────────┼" + "────┼" * (len(line) - 1) + "────────┤")

        else:
            print("\n└─────────────┴" + "────┴" * (len(line) - 1) + "────────┘\n")

def print_new_table(new_data):
    num = 30
    print("┌─────────────┬" + "─" * ((num + 1) * (len(new_data[0]) - 1) - 1) + "┬" + "─" * num + "┐")
    print("│ Поставщики  │ Потребители" + " " * ((num + 1) * (len(new_data[0]) - 1) - 13) + "│ Запасы" + " " * (num - 7) + "│")
    print(end = "│             ├" + ("─" * num + "┬") * (len(new_data[0]) - 2) + "─" * num + "┤" + " " * num + "│\n│             │")

    for i in range(len(new_data[0]) - 1):
        print(end = f" B{i + 1}" + " " * (num - 3) + "│")

    print(" " * num + "│\n├─────────────┼" + ("─" * num + "┼") * (len(new_data[i]) - 1) + "─" * num + "┤")

    for i in range(len(new_data)):
        if i != len(new_data) - 1:
            print(end = f"│ A{i + 1}          │")

            for j in range(len(data[i])):
                if j != len(data[i]) - 1:
                    print(end = f" {data[i][j]:2}" + " " * (num - 3) + "│")

                else:
                    print(end = f" {str(new_data[i][j])[1:-1]:{num - 2}} │")

            print(end = "\n│             │")

            for j in range(len(new_data[i])):
                if j != len(new_data[i]) - 1:
                    print(end = " " * (num - 3) + f"{new_data[i][j]:2} │")

                else:
                    print(end = " " * num + "│")

            print("\n├─────────────┼" + ("─" * num + "┼") * (len(new_data[i]) - 1) + "─" * num + "┤")

        else:
            print(end = "│ Потребности │")

            for j in range(len(new_data[i])):
                if j != len(data[i]) - 1:
                    print(end = f" {str(new_data[i][j])[1:-1]:{num - 2}} │")

                else:
                    print(end = " " * num + "│")

    print("\n└─────────────┴" + ("─" * num + "┴") * (len(new_data[0]) - 1) + "─" * num + "┘\n")

def strike_out_line(new_data, index):
    for i in range(len(new_data[index])):
        if new_data[index][i] == " ":
            new_data[index][i] = "-"

def strike_out_column(new_data, index):
    for i in range(len(new_data)):
        if new_data[i][index] == " ":
            new_data[i][index] = "-"

def get_z(new_data):
    z = ["", 0]

    for i in range(len(data) - 1):
        for j in range(len(data[i]) - 1):
            if new_data[i][j] not in ("-", " "):
                z[0] += f"{data[i][j]} * {new_data[i][j]} + "
                z[1] += data[i][j] * new_data[i][j]

    return z[0][:-3], z[1]

def get_minimal(new_data, current_pos):
    return min(new_data[current_pos[0]][-1][-1], new_data[-1][current_pos[1]][-1])

def append(new_data, current_pos, number):
    if new_data[current_pos[0]][-1][-1] != 0 and number != 0:
        new_data[current_pos[0]][-1].append(new_data[current_pos[0]][-1][-1] - number)

    if new_data[-1][current_pos[1]][-1] and number != 0:
        new_data[-1][current_pos[1]].append(new_data[-1][current_pos[1]][-1] - number)

    if new_data[current_pos[0]][-1][-1] == 0:
        strike_out_line(new_data, current_pos[0])

    if new_data[-1][current_pos[1]][-1] == 0:
        strike_out_column(new_data, current_pos[1])

def is_filled(new_data):
    for i in range(len(new_data) - 1):
        for j in range(len(new_data[i]) - 1):
            if new_data[i][j] == " ":
                return False

    return True

def northwest_corner_method():
    print("Метод северо-западного угла")
    current_pos = [0, 0]
    new_data = get_new_data()
    print_table()
    print_new_table(new_data)

    while not is_filled(new_data):
        new_data[current_pos[0]][current_pos[1]] = get_minimal(new_data, current_pos)
        append(new_data, current_pos, new_data[current_pos[0]][current_pos[1]])

        if new_data[current_pos[0]+1][current_pos[1]] == " ":
            current_pos[0] += 1

        else:
            current_pos[1] += 1

        print_new_table(new_data)

    z = get_z(new_data)
    print(f"Z = {z[0]} = {z[1]}")

data = get_data()
northwest_corner_method()