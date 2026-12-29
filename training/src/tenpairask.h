// Boards the app's perfect-ten pair is taught from: written by src/tenpairasks.c, played on by src/tenpairplays.c, learned by fitted/tenpairfit.c. Turned as the app asks about them, the lower outer column on the right.
// kind: 0 rivals on one board, 1 the same with a landing that closes the last open outer column (closes marks it), 2 one that an unrelated network calls far worse. Chances are of ten, not of the app's shown one.
typedef struct{int32_t group;int16_t left;int8_t kind,closes;uint16_t rows[20];float pair,first,second,other;}Ask;
