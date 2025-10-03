import json
import re
import networkx as nx
import matplotlib.pyplot as plt

def increment_string(s):
    # Ищем паттерн, где после "q" идет число
    match = re.match(r"(q)(\d+)", s)
    if match:
        prefix, number = match.groups()
        # Увеличиваем число на 1
        incremented_number = int(number) + 1
        # Собираем строку обратно
        return f"{prefix}{incremented_number}"
    else:
        # Если строка не соответствует шаблону, возвращаем как есть
        return s

class DFA:
    def __init__(self, alphabet, start_substring, end_substring):
        self.alphabet = alphabet
        self.start_substring = start_substring
        self.end_substring = end_substring
        self.states = {}
        self.start_state = "q0"
        self.final_states = set()
        self.transitions = {}
        self.state_counter = 0

        if self.validate_input(self.alphabet, self.start_substring, self.end_substring):
            raise ValueError("Ошибка при создании автомата")
        self.build_dfa()

    def validate_input(self, alphabet, start_substring, end_substring):
        hasError = False
        # Проверка алфавита
        if len(alphabet) != len(set(alphabet)):
            print("Алфавит имеет повторяющиеся символы")
            hasError = True

        if not alphabet:
            print("Алфавит не должен быть пустым.")
            hasError = True
        else:
            if "" in alphabet:
                hasError = True
                print("Алфавит содержит пустые элементы.")
            if any(len(char) > 1 for char in alphabet):
                hasError = True
                print("Алфавит должен состоять из одиночных символов, разделенных запятыми.")

        alphabet_set = set(alphabet)
        # Проверка start_substring
        if not start_substring:
            hasError = True
            print("Начальная подцепочка не должна быть пустой.")
        else:
            if not set(start_substring).issubset(alphabet_set):
                hasError = True
                print("Начальная подцепочка должна состоять только из символов алфавита.")
        
        # Проверка end_substring
        if not end_substring:
            hasError = True
            print("Конечная подцепочка не должна быть пустой.")
        else:
            if not set(end_substring).issubset(alphabet_set):
                hasError = True
                print("Конечная подцепочка должна состоять только из символов алфавита.")
        
        return hasError

    def _new_state(self):
        state = f"q{self.state_counter}"
        self.state_counter += 1
        return state

    def build_dfa(self):
        # Шаг 1: Строим состояния для начальной подцепочки
        current_state = self._new_state()
        self.start_state = current_state
        for char in self.start_substring:
            next_state = self._new_state()
            self.transitions[(current_state, char)] = next_state

            current_state = next_state

        # Шаг 2: Строим состояния для произвольной строки до конечной подцепочки
        loop_state = current_state
        intermediate_state = loop_state # Для возврата в серединное состояние при проверке конечной подцепочки
        for char in self.alphabet:
            self.transitions[(loop_state, char)] = loop_state


        next_state = self._new_state()
        end_state_beginning = loop_state # Это состояние где начинается конечная подцепочка
        end_state = loop_state # Это состояние куда мы возвращаемся если в проверяющей строке первые символы конечной подцепочки повторяются слишком много раз
        # Шаг 3: Строим состояния для конечной подцепочки
        for char in self.end_substring:
            for alphabet_char in self.alphabet:
                if alphabet_char != char:
                    self.transitions[(loop_state, alphabet_char)] = intermediate_state
            if char == self.end_substring[0]:
                end_state = increment_string(end_state)
                self.transitions[(loop_state, char)] = end_state
            else:
                self.transitions[(loop_state, prev_char)] = end_state
                end_state = end_state_beginning    
            self.transitions[(loop_state, char)] = next_state
            loop_state = next_state
            next_state = self._new_state()
            prev_char = char

        for alphabet_char in self.alphabet: # Если конечная подцепочка уже встретилась, но строка не закончилась, то каждое состояние переходит назад 
            if alphabet_char != self.end_substring[0]: # Возвращаемся в серединное состояние
                self.transitions[(loop_state, alphabet_char)] = intermediate_state
                #print(f"1added ({loop_state}, {alphabet_char}) = {intermediate_state}")
            elif alphabet_char == self.end_substring[0]: # Идём в 
                self.transitions[(loop_state, alphabet_char)] = increment_string(intermediate_state)
                #print(f"2added ({loop_state}, {alphabet_char}) = {end_state}")
            elif alphabet_char == self.end_substring[-1]:
                self.transitions[(loop_state, alphabet_char)] = next_state
                #print(f"3added ({loop_state}, {alphabet_char}) = {next_state}")
        
        # Помечаем последнее состояние как конечное
        self.final_states.add(loop_state)
        print(f"Последнее состояние - {loop_state}")

    def accepts(self, string):
        current_state = self.start_state
        for char in string:
            if (current_state, char) in self.transitions:
                #print(f"current state = {current_state}")
                current_state = self.transitions[(current_state, char)]
            else:
                return False
        #print(f"current state = {current_state}")
        return current_state in self.final_states

    def print_transitions(self):
        for (state, char), next_state in self.transitions.items():
            print(f"({state},{char}) ----> {next_state}")

    def transition_table(self):
        # Create a sorted list of all states for consistent table layout
        all_states = sorted({state for state, _ in self.transitions} )
        table = {state: {char: "" for char in self.alphabet} for state in all_states}

        # Fill the table with transitions
        for (state, char), next_state in self.transitions.items():
            table[state][char] = next_state

        # Print the table
        header = "\t" + "\t".join(self.alphabet)
        print(header)
        for state in all_states:
            row = state + "\t" + "\t".join(table[state][char] if table[state][char] else "-" for char in self.alphabet)
            print(row)
    
    def check_string(self, string):
        output_log = []
        current_state = self.start_state
        print(f"Начальное состояние: {current_state}\n")
        for idx, char in enumerate(string):
            if (current_state, char) not in self.transitions:
                print(f"Ошибка: символ '{char}' из строки не имеет перехода из состояния {current_state} \nСтрока не принадлежит языку \n")
                if char not in self.alphabet:
                     print(f"Cимвол не принадлежит алфавиту языка.\n")
                return False, "".join(output_log)
            next_state = self.transitions[(current_state, char)]
            print(f"Шаг {idx + 1}: ({current_state}, {char}) → {next_state}")
            current_state = next_state
        if current_state in self.final_states:
            print(f"Конечное состояние: {current_state}")
            print(f"Строка принадлежит языку\n")
        else:
            print(f"Нет перехода для состояния ({current_state}, {char}) \nСтрока не принадлежит языку")
        return current_state in self.final_states

    def visualize(self):
        graph = nx.DiGraph()
        edges = {}

        for (state, char), next_state in self.transitions.items():
            if (state, next_state) not in edges:
                edges[(state, next_state)] = []
            edges[(state, next_state)].append(char)

        for (state, next_state), labels in edges.items():
            graph.add_edge(state, next_state, label=",".join(labels))

        pos = nx.spring_layout(graph)

        plt.figure(figsize=(10, 8))
        colors = []
        for node in graph.nodes:
            if node == self.start_state:
                colors.append("yellow")
            elif node in self.final_states:
                colors.append("orange")
            else:
                colors.append("lightblue")

        nx.draw(
            graph, pos, with_labels=True, node_color=colors, node_size=2000, font_size=10
        )
        edge_labels = nx.get_edge_attributes(graph, "label")
        nx.draw_networkx_edge_labels(graph, pos, edge_labels=edge_labels)
        plt.title("DFA Graph")
        plt.show()
    
    def save_to_json(self, file_path="dfa_transitions.json"):
        states = {state for (state, char), next_state in self.transitions.items()}
        data = {
            "states": list(states),
            "alphabet": self.alphabet,
            "transitions": {
                f"{state},{char}": next_state
                for (state, char), next_state in self.transitions.items()
            },
            "start_state": self.start_state,
            "final_states": list(self.final_states)
        }
        with open(file_path, "w") as file:
            json.dump(data, file, indent=4)