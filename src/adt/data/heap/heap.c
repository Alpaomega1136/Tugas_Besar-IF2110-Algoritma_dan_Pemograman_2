#include "heap.h"

void createHeap(Heap* h, boolean isMaxHeap){
    h->size = 0;
    h->isMaxHeap = isMaxHeap;
}

boolean isEmptyHeap(Heap h){
    return h.size == 0;
}

boolean isFullHeap(Heap h){
    return h.size == HEAP_CAPACITY;
}

void insertHeap(Heap* h, Post* p){
    if(isFullHeap(*h)){
        return;
    }

    // Masukkan di posisi terakhir
    int index = h->size;
    h->buffer[index] = p;
    h->size++;

    while(index > 0){
        int parentIndex = (index - 1) / 2;

        int cmp = timeCompare(h->buffer[index]->created_at, h->buffer[parentIndex]->created_at);
        boolean swap = false;

        if(h->isMaxHeap){
            if(cmp > 0){ // child > parent (nyari yang paling baru)
                swap = true;
            }
        } else {
            if(cmp < 0){ // child < parent (nyari yang paling lama)
                swap = true;
            }
        }

        // proses tukar
        if(swap){
            Post* temp = h->buffer[index];
            h->buffer[index] = h->buffer[parentIndex];
            h->buffer[parentIndex] = temp;

            index = parentIndex;
        } else {
            break;
        }
    }
}

Post* extractTop(Heap* h){
    if(isEmptyHeap(*h)){
        return NULL;
    }

    // akar
    Post* root = h->buffer[0];

    // Pindahkan last element ke root
    h->buffer[0] = h->buffer[h->size - 1];
    h->size--;

    int index = 0;
    while(true){
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int targetIdx = index;

        // Cek left
        if(left < h->size){
            int cmp = timeCompare(h->buffer[left]->created_at, h->buffer[targetIdx]->created_at);
            if(h->isMaxHeap){
                if(cmp > 0){
                    targetIdx = left;
                } 
            } else {
                if(cmp < 0){
                    targetIdx = left;
                }
            }
        }

        // Cek right
        if(right < h->size){
            int cmp = timeCompare(h->buffer[right]->created_at, h->buffer[targetIdx]->created_at);
            if(h->isMaxHeap){
                if(cmp > 0){
                    targetIdx = right;
                } 
            } else {
                if(cmp < 0){
                    targetIdx = right;
                }
            }
        }

        if(targetIdx != index){
            // proses tukar
            Post* temp = h->buffer[index];
            h->buffer[index] = h->buffer[targetIdx];
            h->buffer[targetIdx] = temp;

            index = targetIdx;
        } else {
            break;
        }
    }

    return root;
}