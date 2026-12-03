#include <stdint.h>
#include <stddef.h>
int size(char a[]){
	int r = 0;
	for(int i = 0; a[i] != '\0';i++){
		r = i;
	}
	return r;
}
int cmp(char a[], char b[]){
	if(size(a) != size(b)){
		return 1;
	}
    for(int i = 0; a[i] != '\0';i++){ 
        if(b[i] - a[i] != 0){
            return 1;
        }
    }
    return 0;
}

