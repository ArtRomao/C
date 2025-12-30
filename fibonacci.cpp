#include <iostream>

void fibonacci(int x, int y, int max){
    int z = x + y;

    if((x + y < max) && (z != 0)){
        std::cout << z << '\n';
        x = y;
        y = z;
        return fibonacci(x,y,max);
    }else if(z == 0){
        y = 1;
        std::cout << y << '\n';
        return fibonacci(x,y,max);
    }
}

int main(){
    int max = 150;

    fibonacci(0,0,max);

    return 0;
}