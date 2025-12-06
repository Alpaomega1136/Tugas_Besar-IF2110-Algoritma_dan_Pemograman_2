#include "adt/data/subgroddit.h"
#include "adt/data/commenting.h"

typedef struct {
    char word[100];
    int count;
} WordCount;

typedef struct WCNode *WCAddress;
typedef struct WCNode{
    WordCount info;
    WCAddress next;
} WCNode;

typedef WCAddress WordCounter;


/* I.S. s, time_amount, dan time_unit terdefinisi dan tidak kosong*/
/* F.S. Menampilkan kata yang 'trending' di jangka waktu time_amount dalam satuan time_unit (HOUR/MINUTE/SECOND)*/
void printTrendingWordsInSubgroddit(Subgroddit* s, int time_amount, char* time_unit) ;
