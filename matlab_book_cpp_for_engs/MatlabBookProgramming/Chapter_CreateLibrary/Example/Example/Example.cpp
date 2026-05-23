// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace PlusNameSpace ;

int main(array<System::String ^> ^args)
{
  Console::WriteLine("Create Library for Visual C++") ;

  PlusNameSpace::PlusClass^ objMatlab = gcnew PlusNameSpace::PlusClass() ;

  double db_a = 1.1 ;
  double db_b = 2.2 ;

  MWNumericArray^ mw_a = gcnew MWNumericArray(db_a) ;
  MWNumericArray^ mw_b = gcnew MWNumericArray(db_b) ;

  MWNumericArray^ mw_c ;
  mw_c = (MWNumericArray^)objMatlab->myplus(mw_a, mw_b) ;

  double db_c = mw_c->ToScalarDouble() ;

  Console::WriteLine(db_c) ; 
   
  return 0;
}
