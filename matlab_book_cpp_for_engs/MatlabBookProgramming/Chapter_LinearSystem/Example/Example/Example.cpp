// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace LinearSystemNameSpace ;

void LinearSystemEquations()  ;
void LU_decompression()       ;
void SparseSystem()           ;
void TridiagonalSystem()      ;
void BandMatrixSystem()       ;

static void PrintVector(array<double>^ vector) ;
static void PrintMatrix(array<double,2>^ matrix) ;


int main(array<System::String ^> ^args)
{
  Console::WriteLine("1. Linear System Equations") ;
  LinearSystemEquations() ;

  Console::WriteLine() ;
  Console::WriteLine("2. LU_decompression") ;
  LU_decompression() ;

  Console::WriteLine() ;
  Console::WriteLine("3. Spare System") ;
  SparseSystem() ;

  Console::WriteLine() ;
  Console::WriteLine("4. Tridiagonal") ;
  TridiagonalSystem() ;

  Console::WriteLine() ;
  Console::WriteLine("5. Band matrix") ;
  BandMatrixSystem() ;
   
  return 0;
}

/* **************************** */
void LinearSystemEquations()  
{
  /* Solve general linear system equations Ax = b */
  array<double,2>^ A = {{1.1,  5.6, 3.3} ,
                        {4.4, 12.3, 6.6} ,
                        {7.7,  8.8, 9.9} };

  array<double>^ vectorb = { 12.5, 32.2 , 45.6 } ;

  /* declare variables */
  MWNumericArray^ mw_A        = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_vectorb  = gcnew MWNumericArray(vectorb) ;
  MWNumericArray^ mw_x ;;

  /* call an implemental function */
  LinearSystem^ objMatlab = gcnew LinearSystem() ;
  mw_vectorb = (MWNumericArray^) objMatlab->mytranspose(mw_vectorb) ;
  mw_x       = (MWNumericArray^) objMatlab->mymldivide(mw_A, mw_vectorb) ;

  /* convert back to Cs double  */
  array<double>^ x = (array<double>^)mw_x->ToVector(MWArrayComponent::Real) ;

  /* print out */
  Console::WriteLine("result=\n{0}", mw_x);

  /* or */
  PrintVector(x) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_A       ) ;
  MWArray::DisposeArray( (System::Object^) mw_vectorb ) ; 
  MWArray::DisposeArray( (System::Object^) mw_x       ) ; 

}

/* **************************** */
void LU_decompression()  
{
  /* find lower and upper matrixes */
  array<double,2>^ A = {{1.1,  5.6, 3.3} ,
                        {4.4, 12.3, 6.6} ,
                        {7.7,  8.8, 9.9} };

  /* declare variables */
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;

  array<MWArray^>^ mw_ArrayOut ;
  MWNumericArray^ mw_L ;
  MWNumericArray^ mw_U ;
  MWNumericArray^ mw_P ;

  /* call an implemental function */
  // value of 3 is three of ouput in mylu.m

  LinearSystem^ objMatlab = gcnew LinearSystem() ;
  mw_ArrayOut = (array<MWArray^>^) objMatlab->mylu(3, mw_A) ;

  mw_L = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_U = (MWNumericArray^) mw_ArrayOut[1] ;
  mw_P = (MWNumericArray^) mw_ArrayOut[2] ;

  /* convert back to double  */
  array<double,2>^ L = (array<double,2>^) mw_L->ToArray(MWArrayComponent::Real) ;
  array<double,2>^ U = (array<double,2>^) mw_U->ToArray(MWArrayComponent::Real) ;
  array<double,2>^ P = (array<double,2>^) mw_P->ToArray(MWArrayComponent::Real) ;

  /* print out */
  Console::WriteLine("The lower matrix") ;
  Console::WriteLine("L = \n{0}", mw_L)  ;

  Console::WriteLine("The upper matrix")   ;
  Console::WriteLine("U = \n{0}", mw_U)    ;

  Console::WriteLine("P = \n{0}", mw_P)    ;

  /* or */
  PrintMatrix(L) ;
  PrintMatrix(U) ;
  PrintMatrix(P) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_A       ) ;
  MWArray::DisposeArray( (System::Object^) mw_ArrayOut) ; 
  MWArray::DisposeArray( (System::Object^) mw_L       ) ; 

  MWArray::DisposeArray( (System::Object^) mw_U       ) ;
  MWArray::DisposeArray( (System::Object^) mw_P       ) ; 
 
}

/* **************************** */
void SparseSystem()  
{
  /*
  A = 0        0        0        0        1.1
      0        2.2      0        0        0    
      3.3      0        0        0        0
      0        0        0        6.6      0
      0        0        5.5      0        0

  b =  11.1    0        22.2     0        33.3
  */

  /* Solve general linear system equations Ax = b */
  array<double,2>^ A = { {0  ,    0  ,    0  ,   0  ,    1.1 } ,
                         {0  ,    2.2,    0  ,   0  ,    0   } ,
                         {3.3,    0  ,    0  ,   0  ,    0   } ,
                         {0  ,    0  ,    0  ,   6.6,    0   } ,
                         {0  ,    0  ,    5.5,   0  ,    0   } } ;

  array<double>^ vectorb = {11.1,   0  ,    22.2,  0  ,    33.3} ;

  /* declare variables */
  MWNumericArray^ mw_A         = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_vectorb   = gcnew MWNumericArray(vectorb) ;
  MWNumericArray^ mw_x ;

  /* call an implemental function */
  LinearSystem^ objMatlab = gcnew LinearSystem() ;
  mw_vectorb = (MWNumericArray^) objMatlab->mytranspose(mw_vectorb) ;

  mw_A       = (MWNumericArray^) objMatlab->mysparse(mw_A) ;
  mw_vectorb = (MWNumericArray^) objMatlab->mysparse(mw_vectorb) ;

  mw_x       = (MWNumericArray^) objMatlab->mymldivide(mw_A, mw_vectorb) ;
  mw_x       = (MWNumericArray^) objMatlab->myfull(mw_x) ;

  /* convert back to Cs double  */
  array<double>^ x = (array<double>^) mw_x->ToVector(MWArrayComponent::Real) ;

  /* print out */
  Console::WriteLine("Solution x :\n{0}", mw_x);

  /* or */
  PrintVector(x) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_A       ) ;
  MWArray::DisposeArray( (System::Object^) mw_vectorb ) ; 
  MWArray::DisposeArray( (System::Object^) mw_x       ) ; 

}

/* **************************** */
void TridiagonalSystem()  
{
  array<double,2>^ B = gcnew array<double,2> (6,6) ;

  /* columns 1 */ 
  B[0,0] = 1.1 ;
  B[1,0] = 1.2 ;
  B[2,0] = 1.3 ;
  B[3,0] = 1.4 ;
  B[4,0] = 1.5 ;
  B[5,0] = 1.6 ;

  /* columns 2 */ 
  B[0,1] = 4.1 ;
  B[1,1] = 4.2 ;
  B[2,1] = 4.3 ;
  B[3,1] = 4.4 ;
  B[4,1] = 4.5 ;
  B[5,1] = 4.6 ;

  /* columns 3 */
  B[0,2] = 2.1 ;
  B[1,2] = 2.2 ;
  B[2,2] = 2.3 ;
  B[3,2] = 2.4 ;
  B[4,2] = 2.5 ;
  B[5,2] = 2.6 ;

  array<double>^ db_vectord = gcnew array<double> (6) ;
  db_vectord[0] = 1.2  ;
  db_vectord[1] = 4.5  ;
  db_vectord[2] = 5.6  ;
  db_vectord[3] = 12.4 ;
  db_vectord[4] = 7.8  ;
  db_vectord[5] = 6.8  ;

  // The size of the matrix A
  int row = 6 ;
  int col = 6 ;
  int band = 3;  /* tridiagnal, band width */

  // Establish the row size=m, and column size=n of the bufferA
  int m = row ;
  int n = col + (band-1) ;

  array<double>^ d = { 0, 1, 2 }; /* for band=3, start from 0 */

  int rowB = row  ;
  int colB = band ;

  /* declare mxArray variables */
  MWNumericArray^  mw_B        = gcnew MWNumericArray(B) ;
  MWNumericArray^  mw_bufferA  ;
  MWNumericArray^  mw_A ;

  MWNumericArray^  mw_d        = gcnew MWNumericArray(d) ;
  MWNumericArray^  mw_vectord  = gcnew MWNumericArray(db_vectord) ;
  MWNumericArray^  mw_x ;

  /* call an implemental function */
  LinearSystem^ objMatlab = gcnew LinearSystem() ;

  /* create a sparse matrix mw_bufferA from column-matrix B  */
  mw_bufferA = (MWNumericArray^) objMatlab->myspdiags(mw_B, mw_d, m, n);
  mw_bufferA = (MWNumericArray^) objMatlab->myfull(mw_bufferA) ;

  /* plot to see */
  Console::WriteLine("The buffer matrix A:") ;
  Console::WriteLine(mw_bufferA);

  /* extract the need-matrix from the buffter matrix, 
    (start at 1 following MATLAB in m.file )
     from row 1 to row 6(=m) and from column 2(=start+1) to column 7(=n-1) */
  mw_A = (MWNumericArray^) objMatlab->myextractmatrix(mw_bufferA, 1, row, 2, 7);

  /* plot to see */
  Console::WriteLine("The need-matrix A:") ;
  Console::WriteLine(mw_A);

  /* solve the tridiagnal system equations */
  mw_A       = (MWNumericArray^) objMatlab->mysparse(mw_A)               ;

  mw_vectord = (MWNumericArray^) objMatlab->mytranspose(mw_vectord)      ;
  mw_vectord = (MWNumericArray^) objMatlab->mysparse(mw_vectord)         ;

  mw_x       = (MWNumericArray^) objMatlab->mymldivide(mw_A, mw_vectord) ;
  mw_x       = (MWNumericArray^) objMatlab->myfull(mw_x)                 ;

  /* convert back to Cs double  */
  array<double>^ x = (array<double>^) mw_x->ToVector(MWArrayComponent::Real) ;

  /*print out */
  Console::WriteLine("Tridiagnal system solution:") ;
  Console::WriteLine(mw_x);

  /* or */
  PrintVector(x) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_B       ) ;
  MWArray::DisposeArray( (System::Object^) mw_bufferA ) ; 
  MWArray::DisposeArray( (System::Object^) mw_A       ) ; 

  MWArray::DisposeArray( (System::Object^) mw_d       ) ;
  MWArray::DisposeArray( (System::Object^) mw_vectord ) ; 
  MWArray::DisposeArray( (System::Object^) mw_x       ) ; 

}

/* **************************** */
void BandMatrixSystem()  
{
  array<double,2>^ B = gcnew array<double,2> (6,4) ;

  /* columns 1 */
  B[0,0] = 1.1 ;
  B[1,0] = 1.2 ;
  B[2,0] = 1.3 ;
  B[3,0] = 1.4 ;
  B[4,0] = 1.5 ;
  B[5,0] = 1.6 ;

  /* columns 2 */
  B[0,1] = 4.1 ;
  B[1,1] = 4.2 ;
  B[2,1] = 4.3 ;
  B[3,1] = 4.4 ;
  B[4,1] = 4.5 ;
  B[5,1] = 4.6 ;

  /* columns 3 */
  B[0,2] = 2.1 ;
  B[1,2] = 2.2 ;
  B[2,2] = 2.3 ;
  B[3,2] = 2.4 ;
  B[4,2] = 2.5 ;
  B[5,2] = 2.6 ;

  /* columns 4 */
  B[0,3] = 7.1 ;
  B[1,3] = 7.2 ;
  B[2,3] = 7.3 ;
  B[3,3] = 7.4 ;
  B[4,3] = 7.5 ;
  B[5,3] = 7.6 ;

  array<double>^ db_vectord = gcnew array<double> (6) ;
  db_vectord[0] = 1.2  ;
  db_vectord[1] = 4.5  ;
  db_vectord[2] = 5.6  ;
  db_vectord[3] = 12.4 ;
  db_vectord[4] = 7.8  ;
  db_vectord[5] = 6.8  ;

  // The size of the matrix A
  int row = 6 ;
  int col = 6 ;

  int band = 4 ;  /* band width */

  // Establish the row size=m, and column size=n
  // of the bufferA

  int m = row ;
  int n = col + (band-1) ;

  array<double>^ d = { 0, 1, 2, 3 }; /* for band = 4; start from 0 */

  int rowB = row  ;
  int colB = band ;

  /* declare mxArray variables */
  MWNumericArray^  mw_B        = gcnew MWNumericArray(B) ;
  MWNumericArray^  mw_bufferA ;
  MWNumericArray^  mw_A ;

  MWNumericArray^  mw_d       = gcnew MWNumericArray(d) ;
  MWNumericArray^  mw_vectord = gcnew MWNumericArray(db_vectord) ;
  MWNumericArray^  mw_x ;

  /* call an implemental function */
  /* create a sparse matrix, size mxn, from column-matrix B  */
              
  LinearSystem^ objMatlab = gcnew LinearSystem() ;

  mw_bufferA = (MWNumericArray^) objMatlab->myspdiags(mw_B, mw_d, m, n);
  mw_bufferA = (MWNumericArray^) objMatlab->myfull(mw_bufferA) ;

  /* plot to see */
  Console::WriteLine("The buffer band-matrix A:") ;
  Console::WriteLine(mw_bufferA);

  /* extract the need-matrix A from the buffter matrix,
      from row 1 to row 6 and from column 2 to column 7 */

  /* extract the need-matrix from the buffter matrix, 
    (start at 1 following MATLAB in m.file )
     from row 1 to row 6(=m) and from column 2(=start+1) to column 7(=n-1) */
  mw_A = (MWNumericArray^) objMatlab->myextractmatrix(mw_bufferA, 1, row, 2, 7);

  /* plot to see */
  Console::WriteLine("The band-need-matrix A:" ) ;
  Console::WriteLine(mw_A);

  /* solve the system equations */
  mw_A       = (MWNumericArray^) objMatlab->mysparse(mw_A)                  ;

  mw_vectord = (MWNumericArray^) objMatlab->mytranspose(mw_vectord)         ;
  mw_vectord = (MWNumericArray^) objMatlab->mysparse(mw_vectord)            ;

  mw_x       = (MWNumericArray^) objMatlab->mymldivide(mw_A, mw_vectord)    ;
  mw_x       = (MWNumericArray^) objMatlab->myfull(mw_x)                    ;

  /* convert back to Cs double  */
  array<double>^ solution_x = (array<double>^) mw_x->ToVector(MWArrayComponent::Real) ;

  /*print out */
  /* convert back to Cs double */
  Console::WriteLine("Band matrix system solution:") ;
  Console::WriteLine(mw_x);

  /* or */
  PrintVector(solution_x) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_B       ) ;
  MWArray::DisposeArray( (System::Object^) mw_bufferA ) ; 
  MWArray::DisposeArray( (System::Object^) mw_A       ) ; 

  MWArray::DisposeArray( (System::Object^) mw_d       ) ;
  MWArray::DisposeArray( (System::Object^) mw_vectord ) ; 
  MWArray::DisposeArray( (System::Object^) mw_x       ) ; 

}

/* ******************************** */
static void PrintVector(array<double>^ vector)
{
  for (int i = 0; i < vector->Length; i++)
  {
    Console::Write("{0} \t", vector[i].ToString() );
    Console::WriteLine();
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
/* ******************************** */
/* ******************************** */
/* ******************************** */
