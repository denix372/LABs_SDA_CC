#include <stdio.h>
#include <stdlib.h>
int nElems;     // numarul de elemente din vector
int *theArray;  // vectorul care trebuie sortat crescator
void quickSort();
void recQuickSort(int left, int right);
int partitie(int left, int right, int pivot);
void swap(int *index1, int *index2);

int main(void) {
    int i, pivot;
    printf("Introduceti dimensiunea vectorului nElems = ");
    scanf("%d", &nElems);
    theArray = (int *)malloc(nElems * sizeof(int));
    // se creeaza vectorul
    for (i = 0; i < nElems; i++) {
        printf("Introduceti elementul a[%d] = ", i);
        scanf("%d", &theArray[i]);
    }

    printf("Vectorul inainte de sortare este\n");
    for (i = 0; i < nElems; i++) printf("a[%d] = %d\n", i, theArray[i]);
    quickSort();  // quicksort
    printf("Vectorul sortat este\n");
    for (i = 0; i < nElems; i++) printf("a[%d] = %d\n", i, theArray[i]);
}  // end main()

void quickSort()
{
 recQuickSort(0, nElems -1);
}

 void recQuickSort(int left, int right) {
    if (right - left <= 0)  // daca dimensiunea < 1,
        return;             // vectorul e deja sortat
    else                    // daca dimensiunea 2
    {
        int pivot = theArray[right];
        // cel mai din dreapta element
        // se stabileste domeniul de partitionare
        int partition = partitie(left, right, pivot);
        recQuickSort(left, partition - 1);
        // se sorteaza partea stanga
        recQuickSort(partition + 1, right);
        // se sorteaza partea dreapta
    }
}  // end recQuickSort()

int partitie(int left, int right, int pivot) {
    int leftPtr = left - 1;                   // index stanga    (dupa ++)
    int rightPtr = right;                     // index dreapta  (dupa --)
    while (1) {                               // se cauta un element mai mare
        while (theArray[++leftPtr] < pivot);  // (nop)
        // se cauta un element mai mic
        while (rightPtr > 0 && theArray[--rightPtr] > pivot);  // (nop)

        if (leftPtr >= rightPtr)
            break;
        else
            // daca indicii se intalnesc,
            // partitia este realizata
            // daca nu
            swap(&theArray[leftPtr], &theArray[rightPtr]);
        // se interschimba
        // elementele
    }  // end while(1)
    swap(&theArray[leftPtr], &theArray[right]);
    // se stabileste indexul pivotului
    return leftPtr;  // se intoarce indexul pivotului
}  // end partitie()

void swap(int *index1, int *index2)
// interschimba doua elemente
{
    int temp = *index1;
    *index1 = *index2;
    *index2 = temp;
}  // end swap()
