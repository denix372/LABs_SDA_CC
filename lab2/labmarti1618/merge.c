#include <stdio.h>
#include <stdlib.h>
int nElems;    // numarul de elemente din vector
int *theArray; // vectorul care trebuie sortat crescator
void mergeSort ();
void recMergeSort (int *workSpace, int lowerBound, int upperBound);
void merge (int *workSpace, int lowPtr, int highPtr, int upperBound);

main(void) {
    int i;
    printf("Introduceti dimensiunea vectorului nElems = ");
    scanf("%d", &nElems);
    theArray = (int*) malloc(nElems * sizeof(int));     

    // se creeaza vectorul
    for (i = 0; i < nElems; i++) {
       printf("Introduceti elementul a[%d] = ", i);
       scanf("%d", &theArray[i]);
    }

    printf("Vectorul inainte de sortare este\n");
    for (i = 0; i < nElems; i++) 
    printf("a[%d] = %d\n ", i, theArray[i]);

    mergeSort();               // sortarea vectorului 
    printf("Vectorul sortat este\n");
    for (i = 0; i < nElems; i++) 
    printf("a[%d] = %d\n", i, theArray[i]);
 }  // end main()
//----------------merge allocation
 void mergeSort()  // apelata de main() 
 {
    // se aloca memorie pentru vectorul de lucru
    int *workSpace = (int *)malloc(nElems * sizeof(int));
    recMergeSort(workSpace, 0, nElems - 1);
}

//-------------------MergeSort----------
void recMergeSort(int *workSpace, int lowerBound, int upperBound) {
    if (lowerBound == upperBound)  // daca domeniul=1,
        return;
    // nu are rost sortarea
    else {  // se gaseste indexul elementului din mijloc
        int mid = (lowerBound + upperBound) / 2;
        // se sorteaza jumatatea inferioara
        recMergeSort(workSpace, lowerBound, mid);
        // se sorteaza jumatatea superioara
        recMergeSort(workSpace, mid + 1, upperBound);
        // se interclaseaza cele doua jumatati
        merge(workSpace, lowerBound, mid + 1, upperBound);
    }  // end else
}  // end recMergeSort()

//------------------------Merging
void merge(int *workSpace, int lowPtr, int highPtr, int upperBound) {
    // lowPtr -indexul de inceput al jumatatii inferioare
    // highPtr -indexul de inceput al jumatatii superioare
    // upperBound -marginea de sus a jumatatii superioare
    // functia calculeaza dimensiunile sub-vectorilor, pornind de la aceste informatii 
    int j = 0;  // index pentru vectorul de lucru
    int lowerBound = lowPtr;
    int mid = highPtr - 1;
    int n = upperBound - lowerBound + 1;
    // numarul de elemente

    while (lowPtr <= mid && highPtr <= upperBound)
        if (theArray[lowPtr] < theArray[highPtr])
            workSpace[j++] = theArray[lowPtr++];
        else
            workSpace[j++] = theArray[highPtr++];
        
    while (lowPtr <= mid) 
        workSpace[j++] = theArray[lowPtr++];
    while (highPtr <= upperBound) 
        workSpace[j++] = theArray[highPtr++];
    for (j = 0; j < n; j++) 
        theArray[lowerBound + j] = workSpace[j];
}  // end merge()


