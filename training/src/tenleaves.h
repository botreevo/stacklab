// What src/tenleaves.c writes and fitted/tenleaffit.c learns from. Values are 100,000 x the chance of ten. left: pieces to come at that board, 0 if it's lost, -1 if the table knows it.
typedef struct{uint16_t rows[20];int16_t left,unused;float own,label;}Leaf;
typedef struct{int32_t position;int16_t many,come;float weight;Leaf leaf[49];}Landing;
