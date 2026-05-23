// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace GeneratingGraphicsNameSpace ;

void SimplePlot() ;
void AnotherSimplePlot(array<double>^ arrayX, array<double>^ arrayY) ;
void PlotDataFromFile() ;
void PlotFromFunctions() ;
void MultiPlotFromArrays() ;
void MultiPlotFromFile() ;

int main(array<System::String ^> ^args)
{
  Console::WriteLine(" Using the plot function. Please wait. ") ; 
  
  // Prolem 1: Plot a simple 2D figure
  SimplePlot() ;
  
  // Prolem : Plot a 2D figure by passing arrays            
  
  array<double>^X = {0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600} ;

  array<double>^Y = {0.4000, 0.2426, 0.1472, 0.0893, 0.0541, 0.0328, 0.0199, 
              0.0121, 0.0073, 0.0044, 0.0027, 0.0016,  0.0010 } ;

  AnotherSimplePlot(X, Y) ;
    
  // Prolem 2: Plot a 2D figure with data from a file
  PlotDataFromFile() ;             
                    
  // Problem 3: Plot multiple figures with data from math functions
   PlotFromFunctions() ;                                    

  // Problem 4: Plot multiple figures with data from arrays
  MultiPlotFromArrays() ;

  // Problem 5: Plot multiple figures with data from a file
  MultiPlotFromFile() ;   

  return 0;
}

/* **************************** */
void SimplePlot() 
{
  array<double>^ db_vectorX =  { 11.1,	22.2 , 33.3  } ;
  array<double>^ db_vectorY =  { 110.1,	220.2, 330.3 } ;

  String^ strColor = "k" ; // k: black, b: blue, r: red

  // Declare mwArray variables 
  MWNumericArray^ mw_X = gcnew MWNumericArray(db_vectorX) ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(db_vectorY) ;

  // Set color, see color symbols in MATLAB Graphics
  MWCharArray^ mw_strColor  = gcnew MWCharArray(strColor)      ;

// Call the implemental function 
  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics() ;
  objMatlab->simplePlot(mw_X, mw_Y, mw_strColor);

  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /*
  Typically you use WaitForFiguresToDie when:
  . There are one or more figures open that were created 
    by a .NET component created by the builder.
  . The method that displays the graphics requires user input before continuing.
  . The method that calls the figures was called from main() in a console program.

  When WaitForFiguresToDie is called, execution of the calling program is blocked 
  if any figures created by the calling object remain open.
  */

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_X ) ;
  MWArray::DisposeArray( (System::Object^) mw_Y ) ; 
}    

/* **************************** */
void AnotherSimplePlot(array<double>^ arrayX, array<double>^ arrayY) 
{
  String^ strColor = "b" ; // k: black, b: blue, r: red

  // Declare mwArray variables 
  MWNumericArray^ mw_X = gcnew MWNumericArray(arrayX) ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(arrayY) ;

  // Set color, see color symbols in MATLAB Graphics
  MWCharArray^ mw_strColor  = gcnew MWCharArray(strColor)      ;

// Call the implemental function
  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics() ;
  objMatlab->simplePlot(mw_X, mw_Y, mw_strColor);
  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strColor ) ;
  MWArray::DisposeArray( (System::Object^) mw_X        ) ; 
  MWArray::DisposeArray( (System::Object^) mw_Y        ) ; 
          
}

/* **************************** */
void PlotDataFromFile()
{
  // Reading data from a file
  String^ fileName = "PlottingFile.txt";
  
  array<MWArray^>^ mw_ArrayOut ;
  MWNumericArray^ mw_X ;
  MWNumericArray^ mw_Y ;

  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics() ;
  String^ delimiter = " " ; // blank. For comma: ","
  int numCol = 2 ;

  // Value of the first 2 is two of ouput of varargout in mytextread.m
  mw_ArrayOut = (array<MWArray^>^)
               objMatlab->mytextread(2, fileName, numCol, delimiter) ;

  mw_X = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_Y = (MWNumericArray^) mw_ArrayOut[1] ;

  // End of Reading data from a file

  // Set color, see color symbols in MATLAB Graphics
  // Plot graphic
  String^ strColor = "r" ; // k: black, b: blue, r: red
  MWCharArray^ mw_strColor  = gcnew MWCharArray(strColor) ;
  objMatlab->simplePlot(mw_X, mw_Y, mw_strColor);

  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_strColor ) ;
  MWArray::DisposeArray( (System::Object^) mw_ArrayOut ) ; 
  MWArray::DisposeArray( (System::Object^) mw_X        ) ; 
  MWArray::DisposeArray( (System::Object^) mw_Y        ) ; 
     
}

/* **************************** */
void PlotFromFunctions() {

  String^ strfunc1 = "cos(t)"          ;
  String^ strfunc2 = "cos(t + pi/3)"   ;
  String^ strfunc3 = "cos(t + 2*pi/3)" ;

  MWCharArray^  strPlot1 = gcnew MWCharArray(strfunc1)	;
  MWCharArray^  strPlot2 = gcnew MWCharArray(strfunc2)	;
  MWCharArray^  strPlot3 = gcnew MWCharArray(strfunc3)	;

  MWCharArray^ markerPlot1 = gcnew MWCharArray("*") ; 
  MWCharArray^ markerPlot2 = gcnew MWCharArray("^") ; 
  MWCharArray^ markerPlot3 = gcnew MWCharArray("o") ; 

  MWCharArray^ colorPlot1 = gcnew MWCharArray("r") ; // red
  MWCharArray^ colorPlot2 = gcnew MWCharArray("b") ; // blue
  MWCharArray^ colorPlot3 = gcnew MWCharArray("k") ; // black

  MWCharArray^  strTitle  = gcnew MWCharArray("Figure Legends " ) ;
  MWCharArray^  strxlabel = gcnew MWCharArray("My x label "	    ) ;
  MWCharArray^  strylabel = gcnew MWCharArray("My y label "	    ) ;

  // Call the implemental function 
  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics();
  objMatlab->multiPlotForFuncs(strPlot1, colorPlot1, markerPlot1,
                              strPlot2, colorPlot2, markerPlot2,
                              strPlot3, colorPlot3, markerPlot3,
                              strTitle, strxlabel , strylabel) ;

  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /* free memory */
  MWArray::DisposeArray( (System::Object^) strPlot1) ;
  MWArray::DisposeArray( (System::Object^) strPlot2) ; 
  MWArray::DisposeArray( (System::Object^) strPlot3) ; 

  MWArray::DisposeArray( (System::Object^) markerPlot1) ;
  MWArray::DisposeArray( (System::Object^) markerPlot2) ; 
  MWArray::DisposeArray( (System::Object^) markerPlot3) ; 

  MWArray::DisposeArray( (System::Object^) colorPlot1) ;
  MWArray::DisposeArray( (System::Object^) colorPlot2) ; 
  MWArray::DisposeArray( (System::Object^) colorPlot3) ; 

  MWArray::DisposeArray( (System::Object^) strTitle ) ;
  MWArray::DisposeArray( (System::Object^) strxlabel) ; 
  MWArray::DisposeArray( (System::Object^) strylabel) ; 

}

/* **************************** */
void MultiPlotFromArrays() 
{
  array<double>^ db_vectort =   {   0.1,   0.2,	 0.3  } ;

  array<double>^ db_vectorY1 =  {  11.1,  22.2, 33.3  } ;
  array<double>^ db_vectorY2 =  {  40.1,  50.2, 60.3  } ;
  array<double>^ db_vectorY3 =  {  70.1,  80.2, 90.3  } ;
  array<double>^ db_vectorY4 =  { 100.1, 110.2,	120.3 } ;

  // Declare mwArray variables 
  MWNumericArray^ mw_t  = gcnew MWNumericArray(db_vectort ) ;

  MWNumericArray^ mw_y1 = gcnew MWNumericArray(db_vectorY1) ;
  MWNumericArray^ mw_y2 = gcnew MWNumericArray(db_vectorY2) ;
  MWNumericArray^ mw_y3 = gcnew MWNumericArray(db_vectorY3) ;
  MWNumericArray^ mw_y4 = gcnew MWNumericArray(db_vectorY4) ;

  // Set properties for MATLAB Graphics
  MWCharArray^ mw_Title  = gcnew MWCharArray("The Title" ) ;  
  MWCharArray^ mw_xlabel = gcnew MWCharArray("time"	    ) ;  
  MWCharArray^ mw_ylabel = gcnew MWCharArray("voltage"	) ;  

  // Call the implemental function 
  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics() ; 
  objMatlab->multiPlotForArrays(mw_t, mw_y1, mw_y2, mw_y3, mw_y4, 
                                mw_Title, mw_xlabel, mw_ylabel ) ;

  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_t ) ;
  MWArray::DisposeArray( (System::Object^) mw_y1 ) ; 
  MWArray::DisposeArray( (System::Object^) mw_y2 ) ; 

  MWArray::DisposeArray( (System::Object^) mw_y3 ) ;
  MWArray::DisposeArray( (System::Object^) mw_y4 ) ; 
  MWArray::DisposeArray( (System::Object^) mw_Title ) ; 

  MWArray::DisposeArray( (System::Object^) mw_xlabel ) ;
  MWArray::DisposeArray( (System::Object^) mw_ylabel ) ; 

}

/* **************************** */
void MultiPlotFromFile() 
{
  // Read data from a file
  String^ fileName = "MultiArrays.csv";

  array<MWArray^>^ mw_ArrayOut  ;
  MWNumericArray^ mw_Col0 ;
  MWNumericArray^ mw_Col1 ;
  MWNumericArray^ mw_Col2 ;
  MWNumericArray^ mw_Col3 ;
  MWNumericArray^ mw_Col4 ;

  GeneratingGraphics^ objMatlab = gcnew GeneratingGraphics() ;
  String^ delimiter = "," ; // comma
  int numCol = 5 ;    

  // Value of the first 5 is five of ouput of varargout in mytextread.m
  mw_ArrayOut = (array<MWArray^>^) 
                 objMatlab->mytextread(5, fileName, numCol, delimiter) ;

  mw_Col0 = (MWNumericArray^) mw_ArrayOut[0] ;
  mw_Col1 = (MWNumericArray^) mw_ArrayOut[1] ;
  mw_Col2 = (MWNumericArray^) mw_ArrayOut[2] ;
  mw_Col3 = (MWNumericArray^) mw_ArrayOut[3] ;
  mw_Col4 = (MWNumericArray^) mw_ArrayOut[4] ;

  // End of Reading data from a file

  //Plot figures
  // Set properties for MATLAB Graphics
  MWCharArray^ mw_Title  = gcnew MWCharArray("The Title");
  MWCharArray^ mw_xlabel = gcnew MWCharArray("time");
  MWCharArray^ mw_ylabel = gcnew MWCharArray("voltage");

  // Call the implemental function
  objMatlab->multiPlotForArrays(mw_Col0, mw_Col1, mw_Col2, mw_Col3, mw_Col4,
                            mw_Title, mw_xlabel, mw_ylabel);

  objMatlab->WaitForFiguresToDie() ; // will continue after close this figure

  /* free memory */
  MWArray::DisposeArray( (System::Object^)  mw_ArrayOut) ;

  MWArray::DisposeArray( (System::Object^)  mw_Col0 ) ; 
  MWArray::DisposeArray( (System::Object^)  mw_Col1 ) ; 
  MWArray::DisposeArray( (System::Object^)  mw_Col2 ) ; 
  MWArray::DisposeArray( (System::Object^)  mw_Col3 ) ;
  MWArray::DisposeArray( (System::Object^)  mw_Col4 ) ; 

  MWArray::DisposeArray( (System::Object^)  mw_Title  ) ; 
  MWArray::DisposeArray( (System::Object^)  mw_xlabel ) ; 
  MWArray::DisposeArray( (System::Object^)  mw_ylabel ) ; 

}