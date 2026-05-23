// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;


int main(array<System::String ^> ^args)
{
  Console::WriteLine("Create Library for Visual C++") ;

  PlusNameSpace::PlusClass^ objMatlab = gcnew PlusNameSpace::PlusClass() ;
   
  return 0;
}
