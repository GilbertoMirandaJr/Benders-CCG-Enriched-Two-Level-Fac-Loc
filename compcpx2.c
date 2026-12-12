

# include <stdlib.h>
# include <string.h>
# include <stdio.h> 

int main (int argc, char *argv[]){
char *comando;
 comando = malloc(1500*sizeof(char));

 strcpy(comando,"g++ -std=c++11 -m64 -fno-strict-aliasing -O -fPIC -fexceptions -Wno-deprecated-declarations -Wno-ignored-attributes -DNDEBUG -DIL_STD -I/usr/ilog/cplex/include -I/usr/ilog/concert/include ");
 strcat(comando,argv[1]);
 strcat(comando," -o ");
 strcat(comando,argv[2]);
  strcat(comando," -L/usr/ilog/cplex/lib/x86-64_linux/static_pic -lilocplex -lcplex -L/usr/ilog/concert/lib/x86-64_linux/static_pic -lconcert -lm -lpthread -ldl");
 //strcat(comando," -L/usr/ilog12/cplex/lib/x86-64_linux/static_pic -lilocplex -lcplex -L/usr/ilog12/concert/lib/x86-64_linux/static_pic -lconcert -lm -lpthread -ldl");
//strcat(comando," -L/usr/ilog127/cplex/lib/x86-64_linux/static_pic -lilocplex -lcplex -L/usr/ilog127/concert/lib/x86-64_linux/static_pic -lconcert -lm -lpthread -ldl");
// printf("%s\n",comando);

 system(comando);
}

