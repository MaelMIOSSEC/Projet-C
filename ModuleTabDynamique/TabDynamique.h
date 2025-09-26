#ifndef _TABDYNAMIQUE_H_
#define _TABDYNAMIQUE_H_

struct tabDynamique {
    void **tab;
    int size;
    int sizeMax;
    int m;
};
typedef struct tabDynamique tabDynamique;

extern tabDynamique* createTab(int m, int sizeMax);

extern void destroyTab(tabDynamique*);

extern void * accessElement(tabDynamique*, int index);

extern void addElementEnd(tabDynamique*, void *value);

extern void addElement(tabDynamique*, int index, void *value);

extern void * searchElement(tabDynamique*, void *value, int (*compare)(void *, void *));

#endif // _TABDYNAMIQUE_H_