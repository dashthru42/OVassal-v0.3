To-Do:

[DONE] Restructure data and add a track-able Position struct in the global scope
[DONE] Fix some wonky functions
[DONE] Make attack-board functions for bishops and queens
[DONE] Write FEN parser.
[DONE] Print game-state Position bitboard with corresponding chars per piece
[DONE]  Debug some slight ambiguities with FEN parser (I believe it prints incorrect pos.)
[   ] Write make-move()
[   ] Write unmake-move
[   ] Write Perft

[DONE] Do massive engine overhaul -- 2 or 3 consecutive evenings should do

Engine is currently very disorganised and several dependencies have not
been define. I have worked on it in a sort of on-demand style but I should build it hierarchically.
Do not re-define redundancies or static expressiongs like print functions
and helper functions.
This will help with deciding future implementations.

[DONE] Generate legal moves
[    ] Write perft and pass perft(1) == 20

jul 30th
[] Rewrite moveGen functions and make them more concise
