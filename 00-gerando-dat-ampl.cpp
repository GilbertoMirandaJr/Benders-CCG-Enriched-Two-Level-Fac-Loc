//===================================================
// Two-level uncapacitated facility location problem
// Authors: Débora Ribeiro - deboralvesribeiro@gmail.com 
//          Ricardo Camargo - risargo@gmail.com
//          Gilberto Miranda - gilbertomirandajr@gmail.com
// Monolitico
//===================================================

#include <iostream> 
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include <sstream>
using namespace std;
#include <ilcplex/ilocplex.h>
#define EPSILON 1e-08
ILOSTLBEGIN
// ==============================================
// data structure 
// ==============================================

typedef struct{
    int nk;                         // potential facilities level 2 (factory)
    int nj;                         // potential facilities level 1 (CD)
    int ni;                         // customers (clientes)
    int njk;
    vector <double> d;              // demands d_i 
    vector <double> dn;             // nominal demands dn_i
    vector <double> dd;             // deviations demand  dd_i
    vector <double> f1;             // fixed costs f_j
    vector <double> f2;             // fixed costs f_k
    vector <vector<double> > c1;    // transportation costs c1_ij
    vector <vector<double> > c2;    // transportation costs c2_jk
    vector <double> Q;              // maximal allowed capacity Q_k
    vector <double> B;              // maximal allowed capacity B_j
    
    int Gamma;                      // uncertainty budget 
    double ex;
    char name[250];
    int typeinst;
} DAT;


void help();
void read_data(char name[],DAT &d);                                       

// ============================================================================================

// main program
// ============================================================================================
IloNum nobb;
IloNum totalTime;
int main ( int argc,  char *argv[]){
    // ===============
    // dat
    // ===============  
    DAT d;
    d.typeinst = (argc > 2) ? atoi(argv[2]) : 1;          // Instances (0) Ro and Tcha or (1) Gap
    if (argc < 2){
        help();
    }
    d.ex = (argc > 2) ? atof(argv[2]) : 1.0;
    read_data(argv[1],d);

    char name[50];
    //char buffer[1000];
    //sprintf(name, "Gap-%d-%d-%d.dat",d.nk,d.nj,d.ni);
    FILE *arquivo1;
        arquivo1=fopen("class3-50-50-100-gamma30.dat","aw+");
        if(arquivo1 == NULL){
            printf("Não foi possivel abrir o arquivo1");
            exit(0);
        }     
        //fprintf (arquivo1,"bertisimas %2s | %5.0f | %8.2f | %8.2f \n", d.name,nobb, mono._of, totalTime);
        fprintf (arquivo1,"param nk := %2d ; \n", d.nk);
        fprintf (arquivo1,"param nj := %2d ; \n", d.nj);
        fprintf (arquivo1,"param ni := %2d ; \n", d.ni);
        fprintf (arquivo1,"param Gamma := %2d ; \n", d.Gamma);
        
        fprintf (arquivo1,"param d := \n");
        int count =0;
        for (int i = 1; i <= d.ni; ++i) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.d[i] );
        }
        fprintf (arquivo1,";\n");
        
        fprintf (arquivo1,"param dd := \n");
        count =0;
        for (int i = 1; i <= d.ni; ++i) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.dd[i] );
        }
        fprintf (arquivo1,";\n");
        
        fprintf (arquivo1,"\n param f1 := \n");
        count = 0;
        for (int j = 1; j <= d.nj; ++j) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.f1[j] );
        }
        fprintf (arquivo1,";\n");

        
        fprintf (arquivo1,"\n param f2 := \n");
        count = 0;
        for (int k = 1; k <= d.nk; ++k) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.f2[k] );
        }
        fprintf (arquivo1,";\n");
        
        ///*
        fprintf (arquivo1,"\n param c1 : \n");
        count = 0; int count2=0;
        for ( int j = 1; j <= d.nj; ++j){
            count2++;
            fprintf (arquivo1,"   %4d ", count2);
        }
        fprintf (arquivo1,":= \n");
        for (int i = 1; i <= d.ni; ++i){
            count++;
            fprintf (arquivo1,"  %2d ", count); 
            for (int j = 1; j <= d.nj; ++j){
                fprintf (arquivo1," %8.4f ", d.c1[i][j] );
            }
            fprintf (arquivo1,"\n");
        }
        fprintf (arquivo1,";\n");
        //*/
       
        count = 0;   count2=0;
        fprintf (arquivo1,"\n param c2 : \n");
        for ( int k = 1; k <= d.nk; ++k){
            count2++;
            fprintf (arquivo1,"   %6d ", count2);
        }
        fprintf (arquivo1," := \n");
        for (int j = 1; j <= d.nj; ++j){
            count++;
            fprintf (arquivo1,"  %2d ", count); 
            for (int k = 1; k <= d.nk; ++k){
                fprintf (arquivo1," %8.4f ", d.c2[j][k] );
            }
            fprintf (arquivo1,"\n");
        }
        fprintf (arquivo1,";\n");
        
        
        fprintf (arquivo1,"\n param Q := \n");
        count = 0;
        for (int j = 1; j <= d.nj; ++j) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.Q[j] );
        }
        fprintf (arquivo1,";\n");
        
        fprintf (arquivo1,"\n param B := \n");
        count = 0;
        for (int k = 1; k <= d.nk; ++k) {
            count++;
            fprintf (arquivo1,"%d  %8.4f \n",count, d.B[k] );
        }
        fprintf (arquivo1,";\n");
        
        fclose(arquivo1);
    

    //catch (IloException& ex) {                                   
      //  cerr << "Error: " << ex << endl;
    //}
    return 0;
}
// ============================================================================================
// ============================================================================================

// ==============================
// function help
// ==============================
void help(){
  cout << endl << endl << "exec [data file] [ex fixed costs] \n " << endl;
  exit(1);
}

// ==============================
// read data
// ==============================
// ==============================
// read data
// ==============================
void read_data(char name[], DAT &d){     
    ifstream arq(name);
    if (!arq.is_open()){
            help();
    }
    strcpy(d.name, name);
    arq >> d.nk;
    arq >> d.nj;
    arq >> d.ni;
    d.njk = d.nj*d.nk;

    //printf (" nk = %3d, nj = %3d, ni = %3d \n", d.nk, d.nj, d.ni); 
  
    d.f1 = vector<double>(d.nj + 1,0.0);
    d.f2 = vector<double>(d.nk + 1,0.0);
    d.d = vector<double>(d.ni + 1,0.0);
    d.dn = vector<double>(d.ni + 1,0.0);
    d.dd = vector<double>(d.ni + 1);
    d.c1 = vector<vector <double > >(d.ni + 1,vector<double>(d.nj +1));
    d.c2 = vector<vector <double > >(d.nj + 1,vector<double>(d.nk +1));
    d.Q = vector<double>(d.nj + 1,0.0);
    d.B = vector<double>(d.nk + 1,0.0);
    register int i, j, k;
    
    //Budget 
    arq >> d.Gamma;
    //printf (" Gamma = %3d\n", d.Gamma);           
    for ( i = 1; i <= d.ni; i++) {
        arq >> d.d[i];
        d.dn[i] = d.d[i];
        arq >> d.dd[i];
        //printf (" d, dn, dd  = %3.2f %3.2f %3.2f \n", d.d[i],d.dn[i], d.dd[i]);         
    } 

    // fixed costs facility k
    for (k = 1; k <= d.nk; ++k){
        arq >> d.f2[k];
    }
    
    // fixed costs facility j
    for (j = 1; j <= d.nj; ++j){
        arq >> d.f1[j];
        //printf (" f1 = %3.2f f2 = %3.2f \n", d.f1[j],d.f2[j]);
        
    }    
    // transportation costs ij;
    for (i = 1; i <= d.ni; ++i){
        for ( j = 1; j <= d.nj; ++j){
            arq >> d.c1[i][j];
            //printf (" c1 = %3.2f \n", d.c1[i][j]);
        }
    }

    // transportation costs jk;
    for (j = 1; j <= d.nj; ++j){
        for ( k = 1; k <= d.nk; ++k){
            arq >> d.c2[j][k];
            //printf (" c12 = %3.2f \n", d.c2[j][k]);
        }
        
    }

    // capacity facility k
    for (k = 1; k <= d.nk; ++k){
        arq >> d.B[k];
        //printf (" B = %3.2f \n", d.B[k]);
    }
        
    // capacity facility J
    for (j = 1; j <= d.nj; ++j){
        arq >> d.Q[j];
        //printf (" Q = %3.2f \n", d.Q[j]);        
    }    

    arq.close();
}

