// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace IntegrationNameSpace ;

void SingleIntegration() ;
void DoubleIntegration() ;

int main(array<System::String ^> ^args)
{
  Console::WriteLine("1. Single integration:");
  SingleIntegration();

  Console::WriteLine("2. Double-integration:");
  DoubleIntegration();
   
  return 0;
}

/* ******************************************* */
void SingleIntegration()
{
  String^ strfunc = "sin(x) + x.^2";

  double db_beginInterval = 0;
  double db_endInterval = 3 * Math.PI; // using the value pi

  /* declare mxArray variables */
  MWCharArray^ mw_strfunc = gcnew MWCharArray(strfunc);
  array<MWArray^>^ mw_ArrayOut ;
  MWNumericArray^ mw_y ;

  /* call an implemental function */
  Integration^ objMatlab = gcnew Integration();

  /* Using Matlab function */
  mw_y = (MWNumericArray^) objMatlab->myquad(mw_strfunc, db_beginInterval, db_endInterval);
  Console::WriteLine(" I =  {0}", mw_y) ;

  /* or */
  double db_y = (double)mw_y;
  Console::WriteLine("Or :") ;
  Console::WriteLine(" I = {0}", db_y);

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_y       ) ;

}
/* ******************************************* */
void DoubleIntegration()
{
  String^ strfunc = "sin(x) + x.^2 + y.^3";

  double db_x1 = 0;
  double db_x2 = 3 * Math.PI; // using the value pi

  double db_y1 = 0;
  double db_y2 = Math.PI;

  /* declare mxArray variables */
  MWCharArray^ mw_strfunc = gcnew MWCharArray(strfunc);
  MWNumericArray^ mw_II ;

  /* call an implemental function */
  Integration^ objMatlab = gcnew Integration();

  /* Using Matlab function */
  mw_II = (MWNumericArray^) objMatlab->mydblquad(mw_strfunc, db_x1, db_x2, db_y1, db_y2);

  Console::WriteLine(" II = {0}", mw_II);

  /* or */
  double db_II = (double)mw_II;
  Console::WriteLine("Or :") ;
  Console::WriteLine(" II = {0}", db_II);

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strfunc ) ;
  MWArray::DisposeArray( (System::Object^) mw_II      ) ;

}
