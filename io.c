#include "io.h"
#include <stdio.h>
void ClearInput(void){
    int ch; while((ch=getchar())!='\n' && ch!=EOF){}
}