// What src/tencounts.c writes and fitted/tencountfit.c learns from. exact: the plain chance of ten, counted out, or -1 where nothing is known and old is only to be held. old: the chance by the network that chose. left: pieces to come after the landing
typedef struct{uint16_t rows[20];float exact,old;}Counted;
typedef struct{int32_t root;int16_t many,left;float weight;Counted at[10];}Lesson;
