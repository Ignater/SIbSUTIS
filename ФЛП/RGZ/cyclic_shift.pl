cyclic_shift(List, N, Result) :-
    length(List, Len),
    N_mod is N mod Len,
    N_shift is Len - N_mod,

    cyclic_shift_helper(List, N_shift, Result).

cyclic_shift_helper(List, 0, List).
cyclic_shift_helper(List, N, Result) :-
    cyclic_shift_helper(List, N, N, Result).

cyclic_shift_helper(ResultShifted, 0, _, ResultShifted).
cyclic_shift_helper([H|T], N, Count, Result) :-
    N_new is N - 1,
    append(T, [H], NewList),
    cyclic_shift_helper(NewList, N_new, Count, Result).