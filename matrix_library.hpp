#ifndef MATRIX_LIBRARY_H
#define MATRIX_LIBRARY_H
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

using namespace std;

class Matrix{
    private:
        int rows;
        int columns;
        vector<vector<double>> data;

    public:
        //matrix
        Matrix(int r,int c);
        void set(int r,int c,double value);    
        double get(int r,int c);
        int getrows();
        int getcoulmns();
        Matrix add(Matrix& other);        
        Matrix multiply(Matrix& other);
        Matrix minus(Matrix& other);
        double determinant();
        Matrix inverse();
        
        
        //vector
        Matrix vectoradd(Matrix& other);  
        Matrix vectorminus(Matrix& other);  
        Matrix vectorcp(Matrix& other);
        double vectordot(Matrix& other);
        double vectornorm();
        Matrix vectorunit();
            




        void printHtml(ofstream& out);
   
     
};
void printHtmlError(ofstream& out, const string& errorMessage);



#endif