
main :-
    load_database('flights.txt', Flights),
    menu(Flights).

menu(Flights) :-
    repeat,
    write('1. Print database'), nl,
    write('2. add'), nl,
    write('3. delete'), nl,
    write('4. find_cheapest_flights_to_destination'), nl,
    write('5. exit'), nl,
    read(Choice),
    execute_task(Choice, Flights).

execute_task(1, Flights) :-
    view_database(Flights).

execute_task(2, Flights) :-
    write('enter num new: '),
    read(N),
    add_records(N, Flights).

execute_task(3, Flights) :-
    write('enter num delete: '),
    read(N),
    delete_records(N, Flights).

execute_task(4, Flights) :-
    write('enter city: '),
    read(Destination),
    find_cheapest_flights_to_destination(Destination, CheapestFlights),
    write('more cheapest'), write(Destination), write(':\n'),
    print_cheapest_flights(CheapestFlights).

execute_task(5, Flights) :-
    write('saving to file...'), nl.
    % код для сохранения базы данных в файл
    

view_database(F) :-
    write(F), nl.

add_records(0, F) :-
    write('new data added.'), nl.
add_records(N, F) :-
    write('enter new data: '),
    read(NewRecord),
    assertz(NewRecord),
    N1 is N - 1,
    add_records(N1, F).

delete_records(0, F) :-
    write('data deleted.'), nl.
delete_records(N, F) :-
    write('enter data for deletion: '),
    read(RecordToDelete),
    retract(RecordToDelete),
    N1 is N - 1,
    delete_records(N1, F).

find_cheapest_flights_to_destination(Destination, CheapestFlights) :-
    findall(Cost-Flight, (flight(Flight, Destination, Cost)), FlightList),
    sort(0, @=<, FlightList, SortedFlightList),
    min_member(MinCost-_, SortedFlightList),
    findall(Flight, member(MinCost-Flight, SortedFlightList), CheapestFlights).

print_cheapest_flights([]).
print_cheapest_flights([H|T]) :-
    write(H), nl,
    print_cheapest_flights(T).

load_database(FileName, Flights) :-
    open(FileName, read, Str),
    read_records(Str, Flights),
    close(Str).

read_records(Stream, [X|L]):-
    read(Stream, X),
    (X == end_of_file -> L = [], ! ; read_records(Stream, L)).