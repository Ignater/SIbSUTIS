read_line(Stream, Line) :-
    read_line_to_codes(Stream, Codes),
    string_codes(Line, Codes).

split_line(Line, Words) :-
    atomic_list_concat(Words, ' ', Line).

sort_words(Words, SortedWords) :-
    predsort(compare_words, Words, SortedWords).

compare_words(Order, Word1, Word2) :-
    compare(Order, Word1, Word2).

process_line(InStream, OutStream) :-
    read_line(InStream, Line),
    split_line(Line, Words),
    sort_words(Words, SortedWords),
    atomic_list_concat(SortedWords, ' ', SortedLine),
    writeln(OutStream, SortedLine).

process_file(InStream, OutStream) :-
    repeat,
    process_line(InStream, OutStream),
    at_end_of_stream(InStream), !.

main :-
    write('Input file: '),
    read_line(user_input, InFileName),
    write('Output file: '),
    read_line(user_input, OutFileName),
    open(InFileName, read, InStream),
    open(OutFileName, write, OutStream),
    process_file(InStream, OutStream),
    close(InStream),
    close(OutStream),
    write('Done.').

:- main.
