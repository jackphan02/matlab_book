// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace EigensystemNameSpace ;

void EigValueVector() ;
int main(array<System::String ^> ^args)
{
  Console::WriteLine() ;

  Console::WriteLine("Eigenvalues and eigenvectors" ) ;
  EigValueVector() ;

  return 0;
}

/* **************************** */
void EigValueVector()  
{
  array<double,2>^ A = {{ 0, -6, -1} , {6, 2, -16} ,  {-5, 20, -10} } ;
  int row = 3 ;
  int col = 3 ;
  int i, j ;

  // declare mx_Array variables //
  MWNumericArray^ mw_A = gcnew MWNumericArray(A) ;
  array<MWArray^>^ mw_ArrayOut ;

  MWNumericArray^ mw_eigenvectors ;
  MWNumericArray^ mw_eigenvalues  ;

  /* call an implemental function */
  Eigensystem^ objMatlab = gcnew Eigensystem() ;
  mw_ArrayOut = objMatlab->myeig(2, mw_A) ;
  Console::WriteLine("Eigen vectors of the matrix A : \n {0}", mw_ArrayOut) ;

  mw_eigenvectors = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_eigenvalues  = (MWNumericArray^) mw_ArrayOut[1] ;

  /* convert back to double  */
  array<double,2>^ db_eigenvectorsReal = gcnew array<double,2>(row, col) ;
  array<double,2>^ db_eigenvectorsImag = gcnew array<double,2>(row, col) ;

  array<double,2>^ db_eigenvaluesReal = gcnew array<double,2> (row, col) ;
  array<double,2>^ db_eigenvaluesImag = gcnew array<double,2> (row, col) ;

  // Get real values
  db_eigenvectorsReal =(array<double,2>^)mw_eigenvectors->ToArray(MWArrayComponent::Real);
  db_eigenvaluesReal  =(array<double,2>^)mw_eigenvalues->ToArray(MWArrayComponent::Real) ;

  // Get imag values
  if (mw_eigenvectors->IsComplex) {
    db_eigenvectorsImag = (array<double,2>^)
                           mw_eigenvectors->ToArray(MWArrayComponent::Imaginary);
  }
  else {
    // assign value of zero 
    Array::Clear(db_eigenvectorsImag, 0, row*col) ;
  }

  if (mw_eigenvalues->IsComplex) {
    db_eigenvaluesImag  = (array<double,2>^)
                           mw_eigenvalues->ToArray (MWArrayComponent::Imaginary);
  }
  else {
    // assign value of zero
    Array::Clear(db_eigenvaluesImag, 0, row*col) ;
  }

  /* print out */
  Console::WriteLine("Or print out in another way.") ;
  Console::WriteLine("Eigenvalues of the matrix A : " ) ;

  for (i=0; i<row; i++)  
  {
    Console::Write( db_eigenvaluesReal->GetValue(i,i)->ToString() +  " + "  ) ;
    Console::Write( db_eigenvaluesImag->GetValue(i,i)->ToString() +  "i"  + "\n"  ) ;
  }
  
  Console::WriteLine() ;
  Console::WriteLine("Eigenvectors of the matrix A : " ) ;

  for (j=0; j<col; j++ ) 
  {
    Console::WriteLine("Eigenvector {0} is : ", (j+1).ToString()  ) ;

    for (i=0; i<row; i++)  
    {
      Console::Write( db_eigenvectorsReal->GetValue(i,j)->ToString() + " + "  ) ;
      Console::Write( db_eigenvectorsImag->GetValue(i,j)->ToString() + "i" + "\n") ;
    }

    Console::WriteLine() ;
  }

  Console::WriteLine() ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_A           ) ;
  MWArray::DisposeArray( (System::Object^) mw_ArrayOut    ) ; 

  MWArray::DisposeArray( (System::Object^) mw_eigenvectors) ;
  MWArray::DisposeArray( (System::Object^ )mw_eigenvalues ) ; 
 
}

