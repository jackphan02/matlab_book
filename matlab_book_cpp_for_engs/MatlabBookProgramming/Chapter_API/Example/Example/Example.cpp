// Example.cpp : main project file.

#include "stdafx.h"

using namespace System ;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

////////////// References ////////////////
void SimplePlus() ;
void PlusComplexNumbers() ;

void PlusRealVectors() ;
void PlusComplexVectors() ;

void LinearSolve() ;

void API_Plot() ;

void PrintVector(array<double>^ vector) ;
static void PrintMatrix(array<double,2>^ matrix) ;

/* ************************************* */
int main(array<System::String ^> ^args)
{
  //// I . Scalar
  //// 1. Put scalars in MATLAB Workspace
  //// 2. Get a scalar from MATLAB Workspace
  Console::WriteLine() ;
  SimplePlus() ;

  //Console::WriteLine() ;
  //PlusComplexNumbers() ;

  //// II. Vector
  //// 1. Put a vector in MATLAB API
  //// 2. Get a vecotr from MATLAB API
  Console::WriteLine() ;
  PlusRealVectors() ;

  Console::WriteLine() ;
  PlusComplexVectors() ;

  // III. Matrix
  // 1. Put a matrix in MATLAB  Workspace
  // 2. Get a matrix from MATLAB Workspace
  Console::WriteLine() ;
  LinearSolve() ; 

  // IV. Plot 
  // 1. Put a string in MATLAB Workspace
  // 2. Plot graphic from MATLAB Workspace
  Console::WriteLine() ;
  API_Plot() ;

  return 0;
}

/* *************************************** */
void SimplePlus() {

  // 1. Get Matlab Workspace object
  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;

  // 2. Set data
  double db_a = 1.1 ;
  double db_b = 2.2 ;
  
  // 3. Assing data to Matlab variables
  matlab->PutWorkspaceData("ml_a", "base", db_a) ; 
  matlab->PutWorkspaceData("ml_b", "base", db_b) ;
  
  // 4. Perform tasks in Matlab Workspace
  matlab->Execute("ml_c = ml_a + ml_b") ;
  
  // 5. Get data from Matlab variable
  System::Object^ obj_c ;
  matlab->GetWorkspaceData("ml_c", "base", obj_c) ;

  // 6. Print out
  double db_c = 0 ;
  db_c = (double) obj_c ;

  Console::WriteLine("Simple task in Matlab Workspace :") ;
  Console::WriteLine(db_c.ToString()) ;

}

/* *************************************** */
void PlusComplexNumbers() {

  // 1. Get Matlab Workspace object
  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;

  // 2. Set data
  double a_real = 1.1    ; 
  double a_imag = 101.1  ;

  double b_real = 2.2    ;
  double b_imag = 202.2  ;

  // 3. Assing data to Matlab variables
  matlab->PutWorkspaceData("ml_aReal", "base", a_real) ;
  matlab->PutWorkspaceData("ml_aImag", "base", a_imag) ;

  matlab->PutWorkspaceData("ml_bReal", "base", b_real) ;
  matlab->PutWorkspaceData("ml_bImag", "base", b_imag) ;

  // 4. Perform tasks in Matlab Workspace
  matlab->Execute(" ml_aComp = complex(ml_aReal, ml_aImag) ; ") ;
  matlab->Execute(" ml_bComp = complex(ml_bReal, ml_bImag) ; ") ;

  //// Execute
  matlab->Execute(" ml_cComp = ml_aComp + ml_bComp ; " ) ;

  //// Assign data in Matlab
  matlab->Execute(" ml_cReal = real(ml_cComp) ; ") ;
  matlab->Execute(" ml_cImag = imag(ml_cComp) ; ") ;

  // 5. Get data from Matlab variable
  System::Object ^obj_cReal, ^obj_cImag ; 

  matlab->GetWorkspaceData("ml_cReal", "base", obj_cReal) ;
  matlab->GetWorkspaceData("ml_cImag", "base", obj_cImag) ;

  // 6. Print out
  double cReal = (double)obj_cReal ;
  double cImag = (double)obj_cImag ;

  Console::WriteLine("Result of a complex number :") ;
  Console::WriteLine("\t Real Part: {0}", cReal.ToString() ) ; 
  Console::WriteLine("\t Imag Part: {0}", cImag.ToString() ) ;

}

/* **************************** */
void PlusRealVectors()
{
  // 1. Get Matlab Workspace object
  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;

  // 2. Set data
  array<double>^ vecAReal = {  0.1,  1.1,   11.1 } ; 
  array<double>^ vecAImag = gcnew array<double> (vecAReal->Length) ;
                 
  array<double>^ vecBReal = {  0.2,  2.2,   22.2 } ;
  array<double>^ vecBImag = gcnew array<double> (vecBReal->Length) ;

  // 3. Assing data to Matlab variables
  matlab->PutFullMatrix("ml_vecAComp", "base", vecAReal, vecAImag) ;
  matlab->PutFullMatrix("ml_vecBComp", "base", vecBReal, vecBImag) ;

  // 4. Perform tasks in Matlab Workspace
  matlab->Execute( " ml_vecCComp = ml_vecAComp + ml_vecBComp ; " ) ;
  
  // 5. Get data from Matlab variable
  array<double>^ vecC_Real = gcnew array<double> (vecAReal->Length) ;
  array<double>^ vecC_Imag = gcnew array<double> (vecAReal->Length) ;

  matlab->GetFullMatrix("ml_vecCComp", "base", vecC_Real, vecC_Imag); 

  // 6. Print out
  Console::WriteLine("Result of a real vector") ; 
  PrintVector(vecC_Real) ;

  // Imag part will be zero
}

/* **************************** */
void PlusComplexVectors()
{
  // 1. Get Matlab Workspace object
  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;

  // 2. Set data
  array<double>^ vecAReal = {  0.1,  1.1,   11.1 } ; 
  array<double>^ vecAImag = {100.1, 101.1, 111.1 } ;
                 
  array<double>^ vecBReal = {  0.2,  2.2,   22.2 } ;
  array<double>^ vecBImag = {200.2, 202.2, 222.2 } ;

  // 3. Assing data to Matlab variables
  matlab->PutFullMatrix("ml_vecAComp", "base", vecAReal, vecAImag) ;
  matlab->PutFullMatrix("ml_vecBComp", "base", vecBReal, vecBImag) ;

  // 4. Perform tasks in Matlab Workspace
  matlab->Execute( " ml_vecCComp = ml_vecAComp + ml_vecBComp ; " ) ;
  
  // 5. Get data from Matlab variable
  array<double>^ vecC_Real = gcnew array<double> (vecAReal->Length) ;
  array<double>^ vecC_Imag = gcnew array<double> (vecAReal->Length) ;

  matlab->GetFullMatrix("ml_vecCComp", "base", vecC_Real, vecC_Imag); 

  // 6. Print out
  Console::WriteLine("Result of a complex vector") ;
  Console::WriteLine("Real Part: " ) ; 
  PrintVector(vecC_Real) ;

  Console::WriteLine("Imag Part: " ) ; 
  PrintVector(vecC_Imag) ;

}

/* ********************************  */
void LinearSolve() {

  // 1. Get Matlab Workspace object
  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;
  
  // 2. Set data  
  array<double,2>^ A = { {1.1, 5.6, 3.3},  {4.4, 12.3, 6.6} , { 7.7, 8.8, 9.9} } ;
  array<double>^   b = { 12.5, 32.2 , 45.6 } ;

  // 3. Assing data to Matlab variables
  //// 3a. Assign matrix A to Matlab variable ml_A 
  int row, col;
	row = A->GetUpperBound(0) - A->GetLowerBound(0) + 1;
	col = A->GetUpperBound(1) - A->GetLowerBound(1) + 1;

  array<double>^ buffA = gcnew array<double>(row*col) ;

  int i, j ;
  int k=0 ;
  //// Extract data following column order
  //// We need to set this format to build matrix ml_A for the function reshape(..) as the same
  //// format of the given matrix A (because MATLAB assign a matrix from a vector
  //// by extracting its data then putting on column0, column1, ... columnN)
  for(j=0; j<col; j++) { // loop from column first
    for (i=0; i<row; i++) {

      buffA[k] = A[i,j] ;
      k++ ;

    }
  }
  /*
  //// Vector buffA will be
  for each (double ele in buffA) {
    Console::WriteLine( ele.ToString() ) ;    
  }
    1.1
    4.4
    7.7

    5.6
    12.3
    8.8

    3.3
    6.6
    9.9
  */

  //// Create a dummy image matrix for requirement of function PutFullMatrix(..)
  array<double>^ buffA_imag = gcnew array<double> (buffA->Length) ;
  System::Array::Clear(buffA_imag, 0, buffA->Length) ;

  matlab->PutFullMatrix("ml_A", "base", buffA, buffA_imag) ;

  //// 3a. Assign vector b to Matlab variable ml_b
  array<double>^ b_imag = gcnew array<double> (b->Length) ;
  System::Array::Clear(b_imag, 0, b->Length) ;

  matlab->PutFullMatrix("ml_b", "base", b, b_imag) ; // Assign as 1-D with ONE column

  /* Vector b will be:
  12.5
  32.2
  45.6
  */

  // 4. Perform tasks in Matlab Workspace
  //MATLAB workspace tasks : Solve Ax = b, and get a vector x and an upper matrix U. 
  //The problem Ax = b is solved here as the purpose 
  //of showing the use of the MATLAB workspace in a C++ function. 

  //matlab->Execute("ml_B = reshape(ml_A, 3, 3) ; ") ;
  String^ task =    "ml_B = reshape(ml_A, " + row.ToString() + "," + col.ToString() + ");";

  // Matrix ml_B will be
  /*
     1.1, 5.6 , 3.3 
     4.4, 12.3, 6.6
     7.7, 8.8 , 9.9
  */

  matlab->Execute(task) ;
  matlab->Execute(" ml_vectorX = mldivide(ml_B, ml_b) ; ") ;
  matlab->Execute(" [ml_L, ml_U, ml_P] = lu( ml_B ); ") ; 

  // 5. Get data from Matlab variable
  //// 5a. Get vector solution X
  array<double>^ vecX_Real = gcnew array<double> (row) ;
  array<double>^ vecX_Imag = gcnew array<double> (row) ;

  matlab->GetFullMatrix("ml_vectorX", "base", vecX_Real, vecX_Imag); 

  //// 5b. Get matrix U
  array<double>^ vecU_Real = gcnew array<double> (buffA->Length) ;
  array<double>^ vecU_Imag = gcnew array<double> (buffA->Length) ;

  //matlab->Execute("mlvec_U = reshape(ml_U, 1, 9) ; ") ;
  String^ task2 =   "mlvec_U = reshape(ml_U, " + "1, " + (buffA->Length).ToString() + ");";

  matlab->Execute(task2) ;

  matlab->GetFullMatrix("mlvec_U", "base", vecU_Real, vecU_Imag) ;

  array<double,2>^ matrix_U = gcnew array<double,2> (row, col) ;

  //// Assign data of the buffer vecU to matrix U
  k = 0 ;
  for(j=0; j<col; j++) { // loop from column first
    for (i=0; i<row; i++) {

      matrix_U[i,j] = vecU_Real[k];
      k++ ;

    }
  }

  //// 6. Print out
  Console::WriteLine("Solution X:") ;
  PrintVector(vecX_Real) ;

  Console::WriteLine("Matrix U:") ;
  PrintMatrix(matrix_U) ;
  
}

/* ********************************  */
void API_Plot() {

  MLApp::MLAppClass^ matlab = gcnew MLApp::MLAppClass() ;
  
  array<double>^ X = {0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600} ;
  array<double>^ imagX = gcnew array<double> (X->Length) ;

  matlab->PutFullMatrix("ml_vectorX", "base", X, imagX) ;

  array<double>^ Y = {0.4, 0.2426, 0.1472, 0.0893, 0.0541, 0.0328, 0.0199, 0.0121, 
                                           0.0073, 0.0044, 0.0027, 0.0016, 0.001} ;

  array<double>^ imagY = gcnew array<double> (X->Length) ;

  matlab->PutFullMatrix("ml_vectorY", "base", Y, imagY) ;

  String^ myColor = "blue" ;
  matlab->PutCharArray("ml_color", "base", myColor) ;

  String^ task = "plot(ml_vectorX, ml_vectorY, ml_color); " ;
  matlab->Execute(task) ;
  matlab->Execute( "grid on; ") ;

  Console::WriteLine("Hit Enter key to close the figure and continue.") ;
  Console::ReadLine() ; // Keep figure staying

}

/* ******************************** */
/* ************* Print out ******* */
/* ******************************** */
static void PrintVector(array<double>^ vector)  
{

  for (int i = 0; i< vector->Length; i++)  
  {        
    Console::Write("{0} \t", vector[i].ToString() ) ;
    Console::WriteLine() ;
  }
}

/* ******************************** */
static void PrintMatrix(array<double,2>^ matrix)  
{  
  int i, j, row, col ;

  row = matrix->GetUpperBound(0) - matrix->GetLowerBound(0) + 1;
  col = matrix->GetUpperBound(1) - matrix->GetLowerBound(1) + 1;

  for (i=0; i<row; i++)  
  {
    for (j=0; j<col; j++) 
    {      
      Console::Write("{0} \t", matrix[i,j].ToString() ) ;
    }
    Console::WriteLine() ;
  }

}


