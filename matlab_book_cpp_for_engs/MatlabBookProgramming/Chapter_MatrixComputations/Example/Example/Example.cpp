// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace MatrixComputationsNameSpace ;

/* ********* References ******************* */
void AddMatrix()        ;
void SubtractMatrix()   ;
void MultipleMatrix()   ;
void DeterminantMatrix();
void InverseMatrix()    ;
void TransposeMatrix()  ;

static void PrintMatrix(array<double,2>^ matrix) ;

/* **************************** */
int main(array<System::String ^> ^args)
{
  Console::WriteLine("Matrix Computations") ;
  Console::WriteLine() ;

  Console::WriteLine("1. Matrix addition") ;
  AddMatrix() ;
  Console::WriteLine() ;

  Console::WriteLine("2. Matrix subtraction") ;
  SubtractMatrix() ;
  Console::WriteLine() ;

  Console::WriteLine("3. Matrix multiplication") ;
  MultipleMatrix();
  Console::WriteLine() ;

  Console::WriteLine("4. Matrix determinant") ;
  DeterminantMatrix() ;
  Console::WriteLine() ;

  Console::WriteLine("Inverse matrix") ;
  InverseMatrix() ;
  Console::WriteLine() ;

  Console::WriteLine("Transpose matrix") ;
  TransposeMatrix() ;
  Console::WriteLine() ;

  return 0;
}

/* ***************************************** */
void AddMatrix() 
{
  array<double,2>^ A = {{ 1.1, 2.2, 3.3} , {4.4, 5.5, 6.6} ,  {7.7, 8.8, 9.9} } ;
  array<double,2>^ B = {{ 11 , 12 , 13 } , {14 , 15 , 16 } ,  {17 , 18 , 19 } } ;

  /* declare variables */
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_B = gcnew MWNumericArray(B) ;
  MWNumericArray^ mw_C = gcnew MWNumericArray()  ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_C = (MWNumericArray^)objMatlab->myplus(mw_A, mw_B) ;

  ///* convert back to double  */
  array<double,2>^ C = ( array<double,2>^ ) mw_C->ToArray(MWArrayComponent::Real) ;

  /* print out */
  Console::WriteLine("result=\n{0}", mw_C);

  /* or */
  Console::WriteLine("Result") ;
  PrintMatrix(C) ;

  /* free memory */  
  MWArray::DisposeArray( (System::Object^)mw_A  ) ;
  MWArray::DisposeArray( (System::Object^)mw_B  ) ;
  MWArray::DisposeArray( (System::Object^)mw_C  ) ;

}

/* ***************************************** */
void SubtractMatrix() 
{
  array<double,2>^ A = {{ 1.1, 2.2, 3.3} , {4.4, 5.5, 6.6} ,  {7.7, 8.8, 9.9} } ;
  array<double,2>^ B = {{ 11 , 12 , 13 } , {14 , 15 , 16 } ,  {17 , 18 , 19 } } ;

  /* declare variables */
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_B = gcnew MWNumericArray(B) ;
  MWNumericArray^ mw_C = gcnew MWNumericArray()  ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_C = (MWNumericArray^)objMatlab->myminus(mw_A, mw_B) ;

  /* convert back to double  */
  array<double,2>^ C = ( array<double,2>^ ) 
                        mw_C->ToArray(MWArrayComponent::Real) ;
  /* print out */
  Console::WriteLine("result=\n{0}", mw_C);

  /* or */
  Console::WriteLine("Result") ;
  PrintMatrix(C) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^)mw_A  ) ;
  MWArray::DisposeArray( (System::Object^)mw_B  ) ;
  MWArray::DisposeArray( (System::Object^)mw_C  ) ;

}

/* ***************************************** */
void MultipleMatrix() 
{
  array<double,2>^ A = { { 1.1, 2.2  , 3.3  , 4.4   }    ,
                         { 5.5, 6.6  , 7.7  , 8.8   }    ,
                         { 9.9, 10.10, 11.11, 12.12 }  } ;

  array<double,2>^ B = {{ 10, 11}, {12, 13}, {14, 15}, {16, 17} } ;

  /* declare variables */
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_B = gcnew MWNumericArray(B) ;
  MWNumericArray^ mw_C = gcnew MWNumericArray()  ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_C = (MWNumericArray^)objMatlab->mymtimes(mw_A, mw_B) ;

  /* convert back to double  */
  array<double,2>^ C = ( array<double,2>^ ) mw_C->ToArray(MWArrayComponent::Real) ;

  /* print out */
  Console::WriteLine("result=\n{0}", mw_C);

  /* or */
  Console::WriteLine("Result") ;
  PrintMatrix(C) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^)mw_A  ) ;
  MWArray::DisposeArray( (System::Object^)mw_B  ) ;
  MWArray::DisposeArray( (System::Object^)mw_C  ) ;

}

/* ***************************************** */
void DeterminantMatrix() 
{
  array<double,2>^ A = {{ 1.1, 2.2, 3.3},  {7.7, 4.4, 9.9} , {4.4, 5.5, 8.8} };

  /* declare variables */
  MWNumericArray^ mw_A    = gcnew MWNumericArray(A);
  MWNumericArray^ mw_detA = gcnew MWNumericArray() ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_detA = (MWNumericArray^)objMatlab->mydet(mw_A) ;

  /* convert back to double  */
  double detA = (double) mw_detA ;

  /* print out */
  Console::WriteLine("result = \n{0}", mw_detA) ;

  /* or */
  Console::WriteLine("Result = \n{0}", detA) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^)mw_A     ) ;
  MWArray::DisposeArray( (System::Object^)mw_detA  ) ;

}

/* ***************************************** */
void InverseMatrix()
{
  array<double,2>^ A = {{ -1 , 1 , 2} , {3 , -1 , 1} , {-1 , 3 , 4}  } ;

  /* declare variables */
  MWNumericArray^ mw_A         = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_inverseA  = gcnew MWNumericArray()  ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_inverseA = (MWNumericArray^)objMatlab->myinv(mw_A) ;

  /* convert back to double  */
  array<double,2>^ inverseA = ( array<double,2>^ )
                              mw_inverseA->ToArray(MWArrayComponent::Real) ;
  /* print out */
  Console::WriteLine("result = \n{0}", mw_inverseA);

  /* or */
  Console::WriteLine("Result") ;
  PrintMatrix(inverseA) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^)mw_A         ) ;
  MWArray::DisposeArray( (System::Object^)mw_inverseA  ) ;

}        

/* ***************************************** */
void TransposeMatrix() 
{
  array<double,2>^ A = {{ -1 , 1 , 2} , {3 , -1 , 1} , {-1 , 3 , 4}  } ;

 /* declare variables */
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;
  MWNumericArray^ mw_transposeA = gcnew MWNumericArray() ;

  /* call an implemental function */
  MatrixComputations^ objMatlab = gcnew MatrixComputations() ;
  mw_transposeA = (MWNumericArray^)objMatlab->mytranspose(mw_A) ;

  /* convert back to double  */
  array<double,2>^ transposeA = ( array<double,2>^ )
                                mw_transposeA->ToArray(MWArrayComponent::Real) ;
  /* print out */
  Console::WriteLine("result = \n{0}", mw_transposeA);

  /* or */
  Console::WriteLine("Result") ;
  PrintMatrix(transposeA) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^)mw_A ) ;
  MWArray::DisposeArray( (System::Object^)mw_transposeA ) ;

}

/* ***************************************** */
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