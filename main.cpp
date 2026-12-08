#include <iostream>

void convert( int time, int* minutes, int* seconds) {
    if (minutes !=0) {
        *minutes = time / 60;
    }
    if (seconds !=0) {
        *seconds = time % 60;
    }
}

int main () {
    int time;
    std::cout<<"vvedite znachenie vremeni: ";
    std::cin>>time;

    int mins = 0;
    int secs = 0;

    convert (time, &mins, &secs);
    std::cout<<time<<" sec "<<mins<<"  min. and  "<<secs<<"  secs."<<std::endl;
    return 0;
}
