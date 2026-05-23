// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace ODENameSpace ;

void FirstOrder() ;
void FirstOrderGetParticularValues() ;
void SecondOrder() ;

static void PrintVector(array<double>^ vector) ;
static void PrintMatrix(array<double,2>^ matrix) ;

int main(array<System::String ^> ^args)
{
  Console::WriteLine("ODE problems.") ;

  Console::WriteLine("1. First order ODE.") ;
  FirstOrder() ;

  Console::WriteLine() ;
  Console::WriteLine("1a. First order ODE. Get particular values") ;
  FirstOrderGetParticularValues() ;

  Console::WriteLine() ;
  Console::WriteLine("2. Second order ODE.") ;
  SecondOrder()  ;

  return 0;
}

/* **************************** */
void FirstOrder()  
  {
  /* Calculating first order ODE */ 
  //String strfunc = "2+y" ;

  String^ strfunc = "cos(t)" ;

  double db_y0 = 2.2    ; /* initial condition at t0        */

  array<double>^db_tspan = gcnew array<double> (2)    ;
  db_tspan[0] = 0.2    ; /* begin interval t0 = 0.2        */
  db_tspan[1] = 6.5    ; /* end interval, we choose this    */

  /* declare mxArray variables */
  MWCharArray^ mw_strfunc  = gcnew MWCharArray(strfunc)      ;
  MWNumericArray^ mw_tspan = gcnew MWNumericArray(db_tspan)  ;
  array<MWArray^>^ mw_ArrayOut   ;
  MWNumericArray^ mw_t      ;
  MWNumericArray^ mw_y      ;

  /* call an implemental function */
  ODE^ objMatlab = gcnew ODE() ;

  /* mx_tspan is a column vector when using in the following function */
  /* call an implemental function */
  mw_ArrayOut = (array<MWArray^>^)objMatlab->myode45firstorder(2, mw_strfunc, mw_tspan, db_y0) ;
  mw_t        = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_y        = (MWNumericArray^) mw_ArrayOut[1] ;

  /* convert back to double  */
  array<double>^ db_t = (array<double>^)mw_t->ToVector(MWArrayComponent::Real);
  array<double>^ db_y = (array<double>^)mw_y->ToVector(MWArrayComponent::Real);

  Console::WriteLine("The column of time");
  Console::WriteLine(mw_t) ;

  /* or */
  PrintVector(db_t) ;

  Console::WriteLine("The column of the function values y") ;
  Console::WriteLine(mw_y) ;
              
  /* or */
  PrintVector(db_y) ;

  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_tspan   ) ; 
  MWArray::DisposeArray( (System::Object^) mw_t       ) ; 
  MWArray::DisposeArray( (System::Object^) mw_y       ) ; 

}

/* **************************** */
void FirstOrderGetParticularValues()  
{
  /* Calculating first order ODE */ 
  String^ strfunc = "6.4*t.^2 - 3.8*t*y" ;
  double db_y0 = 1.24  ; /* initial condition at t0           */

  array<double>^ db_tspan = gcnew array<double> (4)  ;
  db_tspan[0] = 0.15  ; /* begin interval t0 = 0.15           */
  db_tspan[1] = 0.2   ; /* choose a particular time t = 0.2   */
  db_tspan[2] = 2.6   ; /* choose a particular time t = 2.6   */
  db_tspan[3] = 5.0   ; /* choose a particular time t = 5.0   */

  MWCharArray^ mw_strfunc  = gcnew MWCharArray(strfunc)      ;
  MWNumericArray^ mw_tspan = gcnew MWNumericArray(db_tspan)  ;

  array<MWArray^>^ mw_ArrayOut ;
  MWNumericArray^ mw_t         ;
  MWNumericArray^ mw_y         ;

  /* mx_tspan is a column vector when using in the following function */
  /* convert double to mxArray */

  /* call an implemental function */
  ODE^ objMatlab = gcnew ODE() ;
  mw_ArrayOut = (array<MWArray^>^) 
                 objMatlab->myode45firstorder(2, mw_strfunc, mw_tspan, db_y0) ;

  mw_t        = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_y        = (MWNumericArray^) mw_ArrayOut[1] ;

  /* convert back to double  */
  array<double>^ db_t = (array<double>^)mw_t->ToVector(MWArrayComponent::Real);
  array<double>^ db_y = (array<double>^)mw_y->ToVector(MWArrayComponent::Real);

  Console::WriteLine("The column of time") ;
  Console::WriteLine(mw_t) ;

  /* or */
  PrintVector(db_t) ;

  Console::WriteLine("The column of the function values y" ) ;
  Console::WriteLine(mw_y) ;

  /* or */
  PrintVector(db_y);

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_tspan   ) ; 
  MWArray::DisposeArray( (System::Object^) mw_t       ) ; 
  MWArray::DisposeArray( (System::Object^) mw_y       ) ; 
  MWArray::DisposeArray( (System::Object^) mw_ArrayOut) ; 

}

/* **************************** */
void SecondOrder()  
{
  /* Calculating second order ODE */
  String^ strfunc = "cos(3*t) + 2*yprime + 6*y" ;

  array<double>^ db_ybc = gcnew array<double> (2)    ; /* y boundary conditions            */
  db_ybc[0]  = 0.2    ; /* initial condition of y  at t0    */
  db_ybc[1]  = 1.1    ; /* initial condition of y' at t0    */

  array<double>^ db_tspan = gcnew array<double> (2)    ;
  db_tspan[0] = 1.2    ; /* begin interval t0 = 1.2        */
  db_tspan[1] = 2.5    ; /* end interval, we choose this    */

  /* declare mxArray variables */
  MWCharArray^ mw_strfunc  = gcnew MWCharArray(strfunc)      ;
  MWNumericArray^ mw_tspan = gcnew MWNumericArray(db_tspan)  ;
  MWNumericArray^ mw_ybc   = gcnew MWNumericArray(db_ybc)    ;

  array<MWArray^>^ mw_ArrayOut   ;
  MWNumericArray^ mw_t      ;
  MWNumericArray^ mw_y      ;

  /* call an implemental function */
  ODE^ objMatlab = gcnew ODE() ;
  mw_ArrayOut = (array<MWArray^>^)
                 objMatlab->myode45secondorder(2, mw_strfunc, mw_tspan, mw_ybc) ;

  mw_t        = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_y        = (MWNumericArray^) mw_ArrayOut[1] ;            

  /* convert back to double  */
  array<double  >^ db_t = (array<double  >^) mw_t->ToVector(MWArrayComponent::Real) ;
  array<double,2>^ db_y = (array<double,2>^) mw_y->ToArray (MWArrayComponent::Real) ;

  Console::WriteLine("The column of time") ;
  Console::WriteLine(mw_t) ;

  /* or */
  // PrintVector(db_t) ;

  Console::WriteLine("The column of the function values y :") ;
  /* first column of the matrix y */
  int i ;
  int aLength = db_t.Length ;
  for (i=0; i<aLength; i++) 
  {
    Console::Write("{0} ", db_y->GetValue(i,0)->ToString() ) ;
    Console::WriteLine() ;
  }

  Console::WriteLine("The column of the first derivative y' :") ;
  /* second column of the matrix y */
  for (i=0; i<aLength; i++)
  {
    Console::Write("{0} ", db_y->GetValue(i,1)->ToString() ) ;
    Console::WriteLine() ;
  }

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_tspan   ) ; 
  MWArray::DisposeArray( (System::Object^) mw_ybc     ) ; 
  MWArray::DisposeArray( (System::Object^) mw_t       ) ; 
  MWArray::DisposeArray( (System::Object^) mw_y       ) ; 
  MWArray::DisposeArray( (System::Object^) mw_ArrayOut) ; 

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