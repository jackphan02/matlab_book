// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;
using namespace CurveFittingNameSpace ;

void CurveFittingInfo() ;
void CurveFittingPlots() ;
void CurveFittingPlotsAdvance() ;

static void PrintVector(array<double>^ vector) ;
static void PrintMatrix(array<double,2>^ matrix) ;

int main(array<System::String ^> ^args)
{
  Console::WriteLine(" Matlab C++ for Curve Fititng Toolbox. ") ; 

  CurveFittingInfo() ;
  CurveFittingPlots() ;
  CurveFittingPlotsAdvance() ;

  return 0;
}

/* **************************** */
void CurveFittingInfo()
{
  array<double>^ X = {0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600} ;

  array<double>^ Y = {0.4000, 0.2426, 0.1472, 0.0893, 0.0541, 0.0328, 0.0199, 
        0.0121, 0.0073, 0.0044, 0.0027, 0.0016,  0.0010 } ;

  MWNumericArray^ mw_X = gcnew MWNumericArray(X) ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(Y) ;

  MWCharArray^ mwChar_formula          = gcnew MWCharArray()    ;
  MWCellArray^ mwCell_coeffnames       = gcnew MWCellArray()    ;
  MWNumericArray^ mwDouble_coeffvalues = gcnew MWNumericArray() ;
  MWNumericArray^ mwDouble_confint     = gcnew MWNumericArray() ;
  MWStructArray^ mwStructure_info      = gcnew MWStructArray()  ;

  String^ curveFitLib = "exp2" ;
  
  /* Call an implemental function */
  CurveFitting^ objMatlab = gcnew CurveFitting() ;
  mw_X = (MWNumericArray^)objMatlab->mytranspose(mw_X) ;
  mw_Y = (MWNumericArray^)objMatlab->mytranspose(mw_Y) ;

  array<MWArray^>^ mw_ArrayOut = (array<MWArray^>^) 
                                objMatlab->CurveFittings(5,mw_X, mw_Y, curveFitLib) ;
  
  mwChar_formula       = (MWCharArray^)    mw_ArrayOut[0] ;
  mwCell_coeffnames    = (MWCellArray^)    mw_ArrayOut[1] ;
  mwDouble_coeffvalues = (MWNumericArray^) mw_ArrayOut[2] ;
  mwDouble_confint     = (MWNumericArray^) mw_ArrayOut[3] ;
  mwStructure_info     = (MWStructArray^)  mw_ArrayOut[4] ;

  /*
  // This output works as well  
  Console::WriteLine(mwChar_formula      ) ;
  Console::WriteLine(mwCell_coeffnames   ) ;
  Console::WriteLine(mwDouble_coeffvalues) ;
  Console::WriteLine(mwDouble_confint    ) ;
  Console::WriteLine(mwStructure_info    ) ;
  */

  String^ str_formula = mwChar_formula->ToString() ; 
  Console::WriteLine("Curve fitting formula :") ;
  Console::WriteLine(str_formula) ;
  Console::WriteLine() ;

  String^ str_coeffnames = mwCell_coeffnames->ToString() ;
  Console::WriteLine("Coefficient names:") ;
  Console::WriteLine(str_coeffnames) ;
  Console::WriteLine() ;

  array<double>^ db_coeffvalues = ( array<double>^ )
                              mwDouble_coeffvalues->ToVector(MWArrayComponent::Real) ; 
  Console::WriteLine("Coefficient values:") ;
  PrintVector(db_coeffvalues);
  Console::WriteLine() ;

  array<double,2>^ confidentInterval = ( array<double,2>^ )
                                   mwDouble_confint->ToArray(MWArrayComponent::Real) ;
  Console::WriteLine("Confidence interval:");
  PrintMatrix(confidentInterval) ;
  Console::WriteLine() ;

  Console::WriteLine("Error info:") ;
  String^ str_info = mwStructure_info->ToString() ;
  Console::WriteLine(str_info) ;

  // Free memory
  MWArray::DisposeArray( (System::Object^)mw_X         ) ;
  MWArray::DisposeArray( (System::Object^)mw_Y         ) ;
  MWArray::DisposeArray( (System::Object^)mw_ArrayOut  ) ;

  MWArray::DisposeArray( (System::Object^)mwChar_formula        ) ;
  MWArray::DisposeArray( (System::Object^)mwCell_coeffnames     ) ;
  MWArray::DisposeArray( (System::Object^)mwDouble_coeffvalues  ) ;
  MWArray::DisposeArray( (System::Object^)mwDouble_confint      ) ;
  MWArray::DisposeArray( (System::Object^)mwStructure_info      ) ;
}

/* **************************** */
void CurveFittingPlots()
{
  array<double>^ X = {0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600} ;

  array<double>^ Y = {0.4000, 0.2426, 0.1472, 0.0893, 0.0541, 0.0328, 0.0199, 
        0.0121, 0.0073, 0.0044, 0.0027, 0.0016,  0.0010 } ;

  MWNumericArray^ mw_X = gcnew MWNumericArray(X) ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(Y) ;

  MWCharArray^ mwChar_formula          = gcnew MWCharArray()    ;
  MWCellArray^ mwCell_coeffnames       = gcnew MWCellArray()    ;
  MWNumericArray^ mwDouble_coeffvalues = gcnew MWNumericArray() ;
  MWNumericArray^ mwDouble_confint     = gcnew MWNumericArray() ;
  MWStructArray^ mwStructure_info      = gcnew MWStructArray()  ;

  String^ curveFitLib = "poly3" ;

  /* Call an implemental function */  
  CurveFitting^ objMatlab = gcnew CurveFitting() ;
  mw_X = (MWNumericArray^)objMatlab->mytranspose(mw_X) ;
  mw_Y = (MWNumericArray^)objMatlab->mytranspose(mw_Y) ;

  array<MWArray^>^ mw_ArrayOut = (array<MWArray^>^) 
    objMatlab->CurveFittingWithPlots(5,mw_X, mw_Y, curveFitLib) ;

  mwChar_formula       = (MWCharArray^)    mw_ArrayOut[0] ;
  mwCell_coeffnames    = (MWCellArray^)    mw_ArrayOut[1] ;
  mwDouble_coeffvalues = (MWNumericArray^) mw_ArrayOut[2] ;
  mwDouble_confint     = (MWNumericArray^) mw_ArrayOut[3] ;
  mwStructure_info     = (MWStructArray^)  mw_ArrayOut[4] ;

  // This output works as well
  
  Console::WriteLine(mwChar_formula      ) ;
  Console::WriteLine(mwCell_coeffnames   ) ;
  Console::WriteLine(mwDouble_coeffvalues) ;
  Console::WriteLine(mwDouble_confint    ) ;
  Console::WriteLine(mwStructure_info    ) ;
 
  String^ str_formula = mwChar_formula->ToString() ;  
  Console::WriteLine("Curve fitting formula :") ;
  Console::WriteLine(str_formula) ;
  Console::WriteLine() ;

  String^ str_coeffnames = mwCell_coeffnames->ToString() ;
  Console::WriteLine("Coefficient names:") ;
  Console::WriteLine(str_coeffnames) ;
  Console::WriteLine() ;

  array<double>^ db_coeffvalues = (array<double>^)
                            mwDouble_coeffvalues->ToVector(MWArrayComponent::Real) ;
  Console::WriteLine("Coefficient values:") ;
  PrintVector(db_coeffvalues);
  Console::WriteLine() ;

  array<double,2>^ confidentInterval = ( array<double,2>^ )
                            mwDouble_confint->ToArray(MWArrayComponent::Real) ;
  Console::WriteLine("Confidence interval:");
  PrintMatrix(confidentInterval) ;
  Console::WriteLine() ;

  Console::WriteLine("Error info:") ;
  String^ str_info = mwStructure_info->ToString() ;
  Console::WriteLine(str_info) ;

  objMatlab->WaitForFiguresToDie() ;

  // Free memory
  MWArray::DisposeArray( (System::Object^)mw_X         ) ;
  MWArray::DisposeArray( (System::Object^)mw_Y         ) ;
  MWArray::DisposeArray( (System::Object^)mw_ArrayOut  ) ;

  MWArray::DisposeArray( (System::Object^)mwChar_formula        ) ;
  MWArray::DisposeArray( (System::Object^)mwCell_coeffnames     ) ;
  MWArray::DisposeArray( (System::Object^)mwDouble_coeffvalues  ) ;
  MWArray::DisposeArray( (System::Object^)mwDouble_confint      ) ;
  MWArray::DisposeArray( (System::Object^)mwStructure_info      ) ;
}

/* **************************** */
void CurveFittingPlotsAdvance()
{
  array<double>^X = {0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600} ;

  array<double>^Y = {0.4000, 0.2426, 0.1472, 0.0893, 0.0541, 0.0328, 0.0199, 
        0.0121, 0.0073, 0.0044, 0.0027, 0.0016,  0.0010 } ;

  MWNumericArray^ mw_X = gcnew MWNumericArray(X) ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(Y) ;

  MWCharArray^    mwChar_formula       = gcnew MWCharArray()    ;
  MWCellArray^    mwCell_coeffnames    = gcnew MWCellArray()    ;
  MWNumericArray^ mwDouble_coeffvalues = gcnew MWNumericArray() ;
  MWNumericArray^ mwDouble_confint     = gcnew MWNumericArray() ;
  MWStructArray^  mwStructure_info     = gcnew MWStructArray()  ;

  String^ curveFitLib = "poly3" ;
  
  /* Call an implemental function */  
  CurveFitting^ objMatlab = gcnew CurveFitting() ;
  mw_X = (MWNumericArray^)objMatlab->mytranspose(mw_X) ;
  mw_Y = (MWNumericArray^)objMatlab->mytranspose(mw_Y) ;

  String^ graphicTitle = "Curve Fitting Graphics" ;
  String^ xlabel = "Force" ;
  String^ ylabel = "Voltage" ;

  String^ curveFittingColor = "r" ;  // red
  String^ curveDataColor    = "g" ;  // green

  String^ curveFittingLegend = "My curve fitting" ;
  String^ dataLegend         = "My data"          ;

  array<MWArray^>^ mw_ArrayOut = ( array<MWArray^>^ )
                               objMatlab->CurveFittingWithPlotsAdvance(
                                 5,mw_X, mw_Y, curveFitLib,
                                 graphicTitle,xlabel,ylabel, 
                                 curveFittingColor,curveDataColor,
                                 curveFittingLegend,dataLegend ) ;
  
  mwChar_formula       = (MWCharArray^)    mw_ArrayOut[0] ;
  mwCell_coeffnames    = (MWCellArray^)    mw_ArrayOut[1] ;
  mwDouble_coeffvalues = (MWNumericArray^) mw_ArrayOut[2] ;
  mwDouble_confint     = (MWNumericArray^) mw_ArrayOut[3] ;
  mwStructure_info     = (MWStructArray^)  mw_ArrayOut[4] ;

  // This output works as well
  /*
  Console::WriteLine(mwChar_formula      ) ;
  Console::WriteLine(mwCell_coeffnames   ) ;
  Console::WriteLine(mwDouble_coeffvalues) ;
  Console::WriteLine(mwDouble_confint    ) ;
  Console::WriteLine(mwStructure_info    ) ;
  */

  String^ str_formula = mwChar_formula->ToString() ;  
  Console::WriteLine("Curve fitting formula :") ;
  Console::WriteLine(str_formula) ;
  Console::WriteLine() ;

  String^ str_coeffnames = mwCell_coeffnames->ToString() ;
  Console::WriteLine("Coefficient names:") ;
  Console::WriteLine(str_coeffnames) ;
  Console::WriteLine() ;

  array<double>^ db_coeffvalues = (array<double>^)
                           mwDouble_coeffvalues->ToVector(MWArrayComponent::Real) ;
  Console::WriteLine("Coefficient values:") ;
  PrintVector(db_coeffvalues);
  Console::WriteLine() ;

  array<double,2>^ confidentInterval = (array<double,2>^)
                                mwDouble_confint->ToArray(MWArrayComponent::Real) ;
  Console::WriteLine("Confidence interval:");
  PrintMatrix(confidentInterval) ;
  Console::WriteLine() ;

  Console::WriteLine("Error info:") ;
  String^ str_info = mwStructure_info->ToString() ;
  Console::WriteLine(str_info) ;
  objMatlab->WaitForFiguresToDie() ;

  // Free memory
  MWArray::DisposeArray(mw_X         ) ;
  MWArray::DisposeArray(mw_Y         ) ;
  MWArray::DisposeArray(mw_ArrayOut  ) ;

  MWArray::DisposeArray(mwChar_formula       ) ;
  MWArray::DisposeArray(mwCell_coeffnames    ) ;
  MWArray::DisposeArray(mwDouble_coeffvalues ) ;
  MWArray::DisposeArray(mwDouble_confint     ) ;
  MWArray::DisposeArray(mwStructure_info     ) ;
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

