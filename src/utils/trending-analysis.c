#include "trending-analysis.h"

void createWordCount(WordCount* wc, char* word, int count) {
    strCopy(wc->word, word);
    wc->count = count;
}

WCAddress newWCNode(WordCount wc) {
    WCAddress p = (WCAddress)malloc(sizeof(WCNode));
    if (p != NIL) {
        INFO(p) = wc;
        NEXT(p) = NIL;
    }
    return p;
}

void createWordCounter(WordCounter* wcr) {
    *wcr = NIL;
}

void insertWordCount(WordCounter* tab, WordCount wc) {
    WCAddress p = *tab;
    if (p == NIL) {
        (*tab) = newWCNode(wc);
    }
    else {
        while (NEXT(p) != NIL) {
            p = NEXT(p);
        }
        NEXT(p) = newWCNode(wc);
    }
}

boolean isWordInCounter(WordCounter* tab, char* word) {
    WCAddress p = *tab;
    boolean found = false;
    while ((p != NIL) && !found){
        found = strCompare(INFO(p).word, word);
        p = NEXT(p);
    }
    return found;
}

boolean isStopWord(char* word) {
    boolean b = false;
    b = b || strCompare(word, "i");
    b = b || strCompare(word, "what");
    b = b || strCompare(word, "why");
    b = b || strCompare(word, "is");
    b = b || strCompare(word, "how");
    b = b || strCompare(word, "when");
    b = b || strCompare(word, "where");
    b = b || strCompare(word, "while");
    b = b || strCompare(word, "do");
    b = b || strCompare(word, "the");
    b = b || strCompare(word, "then");
    b = b || strCompare(word, "there");
    b = b || strCompare(word, "with");
    b = b || strCompare(word, "this");
    b = b || strCompare(word, "that");
    b = b || strCompare(word, "in");
    b = b || strCompare(word, "at");
    b = b || strCompare(word, "on");
    b = b || strCompare(word, "out");

    return b;
}

void addWordToCounter(WordCounter* tab, char* word) {
    if (isStopWord(word)) {
        return;
    }

    char* lc_word = toLowerStr(word);
    if (isWordInCounter(tab, lc_word)) {
        WCAddress p = *tab;
        while((p != NIL) && !strCompare(INFO(p).word, lc_word)) {
            p = NEXT(p);
        }
        INFO(p).count += 1;
    }
    else {
        WordCount wc;
        createWordCount(&wc, lc_word, 1);
        insertWordCount(tab, wc);
    }

    free(lc_word);
}

boolean isBlank(char c) {
    return c == ';' || c == '.' || c== ':' || c == ',' || c == '\n' || c=='\0' || c <=' ';
}

void addContentToWordCounter(WordCounter *tab, char* content) {
    int i = 0;
    while(content[i] != '\0') {
        int j = 0;
        char currWord[100];
        while(!isBlank(content[i + j]) && j < 99) {
            currWord[j] = content[i + j];
            j++;
        }
        currWord[j] = '\0';

        if (currWord[0] != '\0') {
            addWordToCounter(tab, currWord);
        }

        if (content[i + j] == '\0') {
            break;
        }

        i += j + 1;
    }
}



void trendingAnalysisCommentTree(WordCounter *tab, CommentTree c) {
    if (c->firstChild != NIL) {
        trendingAnalysisCommentTree(tab, c->firstChild);
    }
    if (c->nextSibling != NIL) {
        trendingAnalysisCommentTree(tab, c->nextSibling);
    }
    addContentToWordCounter(tab, c->data.content);
}

void trendingAnalysisPost(WordCounter *tab, Post* p, time_t time_limit) {
    if (time_limit < strToTime(p->created_at)) {
        addContentToWordCounter(tab, p->title);
        addContentToWordCounter(tab, p->content);
        if (p->comments != NIL) {
            trendingAnalysisCommentTree(tab, p->comments);
        }
    }
}

void trendingAnalysisSubgroddit(WordCounter *tab, Subgroddit* s, time_t time_limit) {
    ListPost p = s->posts;
    while(p != NIL) {
        trendingAnalysisPost(tab, &INFO(p), time_limit);
        p = NEXT(p);
    }
}

WordCounter copyWordCounter(WordCounter* wc) {
    WordCounter newWC;
    createWordCounter(&newWC);
    WCAddress p = *wc;
    while(p != NULL) {
        insertWordCount(&newWC, INFO(p));
        p = NEXT(p);
    }
    return newWC;
}

WordCount* getWordCountByIdx(WordCounter* tab, int idx) {
    if (*tab == NULL) {
        return NULL;
    }
    else if (idx == 0) {
        return &INFO(*tab);
    }
    else {
        return getWordCountByIdx(&NEXT(*tab), idx - 1);
    }
}

void deleteWordCount(WordCounter *tab, int idx) {
    WCAddress p;
    if (*tab != NULL && idx >= 0) {
        deleteWordCount(&NEXT(*tab), idx - 1);
        if (idx == 0) {
            p = *tab;
            *tab = NEXT(*tab);
            free(p);
        }
    }
}

int wordCountInContent(char* word, char* content) {
    int i = 0;
    int count = 0;
    while(content[i] != '\0') {
        int j = 0;
        char currWord[100];
        while(!isBlank(content[i + j]) && j < 99) {
            currWord[j] = content[i + j];
            j++;
        }
        currWord[j] = '\0';

        if (currWord[0] != '\0') {
            if (strCompare(word, currWord)) {
                count++;
            }
        }

        if (content[i + j] == '\0') {
            break;
        }

        i += j + 1;
    }
    return count;
}

int wordCountInCommentTree(CommentTree c, char* word) {
    int child_count = 0;
    int sib_count = 0;
    if (c->firstChild != NIL) {
        child_count =  wordCountInCommentTree(c->firstChild, word);
    }
    if (c->nextSibling != NIL) {
        sib_count = wordCountInCommentTree(c->nextSibling, word);
    }
    return child_count + sib_count + 1;
}

int wordCountInPost(Post post, char* word) {
    int commentCount = 0;
    if (post.comments != NULL) {
        commentCount = wordCountInCommentTree(post.comments, word);
    }
    return wordCountInContent(word, post.title) + wordCountInContent(word, post.content) + commentCount;
}


void trendingPostInSubgrodditAnalysis(char* trending_word, Subgroddit* s) {
    Post trendingPost;
    int maxCount = 0;
    PostAddress p = s->posts;
    while(p != NIL) {
        int count = wordCountInPost(p->info, trending_word);
        if (maxCount < count) {
            maxCount = count;
            trendingPost = p->info;
        }
        p = NEXT(p);
    }
    printf(COLOR_LIGHT_BLUE "Hottest topic : \"%s\" in \"%s\"\n" COLOR_RESET, trending_word, trendingPost.title);
}

void sortWordCounter(WordCounter *tab) {
    WordCounter sortedList;
    createWordCounter(&sortedList);
    
    while(*tab != NULL) {
        WCAddress p = *tab;
        int i = 0;
        int extreme = 0;
        int max = INFO(p).count;
        while(p != NULL) {
            if (INFO(p).count > max) {
                extreme = i;
                max = INFO(p).count;
            }
            p = NEXT(p);
            i++;
        }
        WordCount *wc = getWordCountByIdx(tab, extreme);
        insertWordCount(&sortedList, *wc);
        deleteWordCount(tab, extreme);
    }
    *tab = sortedList;
}

void printTrendingWordsInSubgroddit(Subgroddit* s, int time_amount, char* time_unit) {
    int time_diff = time_amount;
    if (strCompare(time_unit, "HOUR")) {
        time_diff *= 3600;
    }
    else if (strCompare(time_unit, "MINUTE")) {
        time_diff *= 60;
    }
    
    time_t time_limit = time(NULL);
    time_limit -= time_diff;
    char* capitalized = toLowerStr(time_unit);
    capitalized[0] += ('A' - 'a');

    WordCounter wc;
    createWordCounter(&wc);
    trendingAnalysisSubgroddit(&wc, s, time_limit);
    if (wc == NIL) {
        printf(COLOR_YELLOW "Subgroddit %s belum memiliki post di %d %s terakhir.\n" COLOR_RESET, s->name, time_amount, capitalized);
        return;
    }
    sortWordCounter(&wc);
    int i = 0;
    char kata[256];
    printf(COLOR_BLUE "\n╔══════════════════════════════════════════════════════════════════════╗\n" COLOR_RESET);
    printf(COLOR_CYAN "               TRENDING IN %s (Last %d %ss)                \n" COLOR_RESET, s->name, time_amount, capitalized);
    printf(COLOR_BLUE "╚══════════════════════════════════════════════════════════════════════╝\n" COLOR_RESET);
    WCAddress p = wc;
    while ((p != NIL) && (i < 5)) {
        sprintf(kata, "\"%s\"", INFO(p).word);
        printf(COLOR_LIGHT_BLUE "%d. %-25s - %d mentions\n" COLOR_RESET, i + 1, kata, INFO(p).count);
        i += 1;
        p = NEXT(p);
    }
    trendingPostInSubgrodditAnalysis(wc->info.word, s);
    free(capitalized);
}