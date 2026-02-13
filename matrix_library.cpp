#include <math.h>
#include "matrix_library.hpp"

Matrix::Matrix(int r,int c){
    rows=r;
    columns=c;
    data.resize(rows,vector<double>(columns,0));
}
void Matrix::set(int r,int c,double value){
    data[r][c]=value;
}
double Matrix::get(int r,int c){
    return data[r][c];
}
int Matrix::getrows(){
    return rows;
}
int Matrix::getcoulmns(){
    return columns;
}
//////////////////////////////////matrix/////////////////////////////////////////////////
Matrix Matrix::add(Matrix& other){
    if (rows!=other.rows || columns!=other.columns){
        throw runtime_error("matrix dimension do not match for addition");
    }
    Matrix result(rows,columns);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < columns; j++)
        {
            result.data[i][j]=data[i][j]+other.data[i][j];
        }
        
    }
    return result;

}
double Matrix::determinant(){
    if (rows==2){
        return data[0][0]*data[1][1]-data[0][1]*data[1][0];
    }
    if(rows!=columns){
        throw runtime_error("matrix must be square");
    }
    if(rows==1){
        return data[0][0];
    }
    double det=0;
    for(int i=0;i<columns;i++){
        Matrix minor(rows-1,columns-1);
        for(int j=1;j<rows;j++){
            int colindex=0;
            for(int k=0;k<columns;k++){
                if(k==i){
                    continue;
                }
                minor.set(j-1,colindex,data[j][k]);
                colindex++;
            }
        }
        det+=pow(-1,i)*data[0][i]*minor.determinant();  
    }
    return det;
}
Matrix Matrix::inverse(){
    if (rows==2 && columns==2){
        double det=determinant();
        if(det==0){
            throw runtime_error("matrix has no inverse");
        }
        Matrix result(2,2);
        result.set(0,0,data[1][1]/det);
        result.set(0,1,-data[0][1]/det);
        result.set(1,0,-data[1][0]/det);
        result.set(1,1,data[0][0]/det);
        return result;
    }
    else{
        throw runtime_error("only 2x2 matrix is suport");
    }
    
}
Matrix Matrix::minus(Matrix& other){
    if (rows!=other.rows || columns!=other.columns){
        throw runtime_error("matrix dimension do not match for addition");
    }
    Matrix result(rows,columns);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < columns; j++)
        {
            result.data[i][j]=data[i][j]-other.data[i][j];
        }
        
    }
    return result;

}
Matrix Matrix::multiply(Matrix& other){
    if(columns!=other.rows){
        throw runtime_error("matrix dimensions do not match for multiplication");

    }
    Matrix result(rows,other.columns);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < other.columns; j++)
        {
            result.data[i][j]=0;
            for (size_t k = 0; k < columns; k++)
            {
                result.data[i][j]+=data[i][k]*other.data[k][j];
            }
            
        }
        
    }
    return result;
    
///////////////////////////////////vectors///////////////////////////////////////
}
Matrix Matrix::vectoradd(Matrix& other){
    if (rows!=1 || other.rows!=1 || columns!=other.columns ){
        throw runtime_error("vectors must be 1XN and same size");
    }
    Matrix result(1,columns);
    for (int j=0;j<columns;j++){
        result.data[0][j]=data[0][j]+other.data[0][j];
    }
    return result;
}
Matrix Matrix::vectorminus(Matrix& other){
    if (rows!=1 || other.rows!=1 || columns!=other.columns ){
        throw runtime_error("vectors must be 1XN and same size");
    }
    Matrix result(1,columns);
    for (int j=0;j<columns;j++){
        result.data[0][j]=data[0][j]-other.data[0][j];
    }
    return result;
}
double Matrix::vectordot(Matrix& other){
    if (rows!=1 || other.rows!=1 || columns!=other.columns ){
        throw runtime_error("vectors must be 1XN and same size");
    }
    double result=0;
    for (int j=0;j<columns;j++){
        result+=data[0][j]*other.data[0][j];
    }
    return result;
}
double Matrix::vectornorm(){
    if (rows!=1 ){
        throw runtime_error("vectors must be 1XN and same size");
    }
    double result=0;
    for (int j=0;j<columns;j++){
        result+=data[0][j]*data[0][j];
    }
    return sqrt(result);
}
Matrix Matrix::vectorunit(){
    double norm=vectornorm();
    if (rows!=1){
        throw runtime_error("vectors must be 1XN and same size");
    }
    Matrix result(1,columns);
    for (int j=0;j<columns;j++){
        result.data[0][j]=data[0][j]/norm;
    }
    return result;
}
Matrix Matrix::vectorcp(Matrix& other){
    if (rows!=1 || other.rows!=1 || columns!=3 || columns!=other.columns ){
        throw runtime_error("vectors must be 1XN and same size");
    }
    Matrix result(1,3);
    result.set(0,0,
        data[0][1]*other.data[0][2] -
        data[0][2]*other.data[0][1]);

    result.set(0,1,
        data[0][2]*other.data[0][0] -
        data[0][0]*other.data[0][2]);

    result.set(0,2,
        data[0][0]*other.data[0][1] -
        data[0][1]*other.data[0][0]);
    return result;
}
////////////////////////////////////////////html////////////////////////////////////////
void Matrix::printHtml(ofstream& out) {

    out << "<table class='table table-bordered text-center'>";

    for (int i = 0; i < rows; i++) {
        out << "<tr>";
        for (int j = 0; j < columns; j++) {
            out << "<td>" << data[i][j] << "</td>";
        }
        out << "</tr>";
    }

    out << "</table>";
}
void printHtmlError(ofstream& out, const string& errorMessage) {
    out << "<div class='alert alert-danger mt-3' role='alert' style='border-right: 5px solid #dc3545; background: #f8d7da; color: #721c24; padding: 15px; border-radius: 8px;'>";
    out << "<h5 style='color: #721c24;'><span style='font-size: 24px; margin-left: 10px;'>⚠️</span> خطا در عملیات:</h5>";
    out << "<p style='margin-bottom: 0; font-size: 16px;'>" << errorMessage << "</p>";
    out << "</div>";
}
 