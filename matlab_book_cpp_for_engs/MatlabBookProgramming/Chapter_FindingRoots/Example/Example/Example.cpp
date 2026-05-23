// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace FindingRootsNameSpace ;

void FindingRootsPolynormial() ;
void FindingZeroFunction() ;


int main(array<System::String ^> ^args)
{   
  Console::WriteLine("Roots of functions.") ;

  FindingRootsPolynormial() ;

  Console::WriteLine("\n") ;
  FindingZeroFunction() ;

  return 0;
}

/* **************************** */
void FindingRootsPolynormial()  
{
  /* 
  Find the solutions of polynomial function:
      f(x) = -x^3 + 7.2x^2 -21x -5  
  */
  int order = 3 ;
  array<double>^ db_coefs = { -1, 7.2, -21, -5 } ;

  /* declare mxArray variables */
  MWNumericArray^ mw_coefs = gcnew MWNumericArray(db_coefs) ;
  MWNumericArray^ mw_x ;

  /* call an implemental function */
  FindingRoots^ objMatlab = gcnew FindingRoots() ;
  mw_x = (MWNumericArray^) objMatlab->myroots(mw_coefs) ;
              
  Console::WriteLine("Solutions of the polynomial function: \n {0}", mw_x) ;

  /* convert back to double  */
  array<double>^ db_xReal = gcnew array<double> (order) ;
  array<double>^ db_xImag = gcnew array<double> (order) ;

  db_xReal = (array<double>^) mw_x->ToVector(MWArrayComponent::Real)      ;

  if ( mw_x->IsComplex ) {
    db_xImag = (array<double>^)mw_x->ToVector(MWArrayComponent::Imaginary) ;
  }
  else {
    // assign value of zero
    Array::Clear(db_xImag, 0, db_xImag->Length) ;
  }

  /* print out */
  Console::WriteLine("Solutions of the polynomial function : ")    ;
  int i ;
  for (i=0; i<order; i++)  
  {
    Console::Write( db_xReal[i].ToString() +  " + " ) ;
    Console::Write( db_xImag[i].ToString() + "i \n" ) ;
  }

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_coefs) ;
  MWArray::DisposeArray( (System::Object^) mw_x    ) ; 

}
     
/* **************************** */
void FindingZeroFunction() 
{
  /* Find the solution of the function f(x) = sin(2*x) + cos(x) + 1  
      fzero(..) returns ONLY ONE SOLUTION near a initial guess value    
      If your problem is complicated, please look at functions 
      in Optimization Tool Box
  */
  double db_initialGuess = 0.9 ;
  String^ strfunc = "sin(2*x) + cos(x) + 1" ;

  /* declare mxArray variables */
  MWCharArray^ mw_strfunc  = gcnew MWCharArray(strfunc)      ;
  MWNumericArray^ mw_x    ;

  /* call an implemental function */
  FindingRoots^ objMatlab = gcnew FindingRoots() ;
  mw_x = (MWNumericArray^)objMatlab->myfzero(mw_strfunc, db_initialGuess) ;

  Console::WriteLine("Solutions of the given function :\n {0}", mw_x ) ;            
 
  /* convert back to double  */
  double db_xReal = (double) mw_x->ToScalarDouble() ;

  Console::WriteLine("Solutions of the given function : " ) ;
  Console::WriteLine( db_xReal.ToString() ) ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_x       ) ;

}

