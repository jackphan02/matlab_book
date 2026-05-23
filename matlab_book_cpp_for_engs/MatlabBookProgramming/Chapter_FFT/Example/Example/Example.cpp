// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace FFTNameSpace ;

void FastFourierTrans1D() ;
void InverseFastFourierTrans1D() ;
void FastFourierTrans2D() ;
void InverseFastFourierTrans2D() ;

int main(array<System::String ^> ^args)
{   
  Console::WriteLine("Fast Fourier Transform.") ;

  Console::WriteLine("1. Fast Fourier Transform in 1D.") ;
  FastFourierTrans1D() ;

  Console::WriteLine("1a. Fast Fourier Transform in inverse of 1D.") ;
  InverseFastFourierTrans1D() ;

  Console::WriteLine("2. Fast Fourier Transform in 2D.") ;
  FastFourierTrans2D() ;

  Console::WriteLine("2a. Fast Fourier Transform in inverse of 2D.") ;
  InverseFastFourierTrans2D() ;

  return 0;
}

/* **************************** */
void FastFourierTrans1D()  
{
  array<double>^ db_X  = { 6, 3, 7, -9, 0, 3, -2, 1 } ; 
  int vectorSize = 8 ;

  /* declare mxArray variables */
  MWNumericArray^ mw_X = gcnew MWNumericArray(db_X) ;
  MWNumericArray^ mw_Y  ;

  /* call an implemental function */
  FFT^ objMatlab = gcnew FFT() ;

  mw_Y = (MWNumericArray^)objMatlab->myfft(mw_X) ;
  Console::WriteLine("Fast Fourier Transform of X : \n{0}", mw_Y) ;

  ///* convert back to double  */
  array<double>^ db_YReal = gcnew array<double> (vectorSize) ;
  array<double>^ db_YImag = gcnew array<double> (vectorSize) ;

  db_YReal = (array<double>^) mw_Y->ToVector(MWArrayComponent::Real) ;

  if (mw_Y->IsComplex) {
    db_YImag = (array<double>^)mw_Y->ToVector(MWArrayComponent::Imaginary);
  }
  else {

    // assign value of zero 
    Array::Clear(db_YImag, 0, db_YImag->Length) ;
  }


  /* print out */
  Console::WriteLine("Or print out in another way.") ;
  Console::WriteLine("Fast Fourier Transform of X : \n") ;
  int i ;
  for (i=0; i<vectorSize; i++)  
  {
    Console::Write( db_YReal[i].ToString() +  " + " ) ;
    Console::Write( db_YImag[i].ToString() +  "i"  + "\n" ) ;
  }
  
  Console::WriteLine("\n") ;
  MWArray::DisposeArray( (System::Object^) mw_X) ;
  MWArray::DisposeArray( (System::Object^) mw_Y) ; 

}

/* **************************** */
void InverseFastFourierTrans1D()  
{
  array<double>^ db_YReal = 
    { 9.00, 13.0711,   1.00, -1.0711, 13.00, -1.0711 , 1.00 , 13.0711};

  array<double>^ db_YImag = 
    { 0   , -1.9289, -14.00, 16.0711, 0    , -16.0711, 14.00, 1.9289 };

  int vectorSize = 8 ;

  /* declare mxArray variables */
  MWNumericArray^ mw_Y = gcnew MWNumericArray(db_YReal, db_YImag) ;

  MWNumericArray^ mw_X ; 
  /* call an implemental function */
  FFT^ objMatlab = gcnew FFT() ;
  mw_X = (MWNumericArray^) objMatlab->myifft(mw_Y) ;
  Console::WriteLine("Inverse Fast Fourier Transform of Y : \n{0}", mw_X ) ;

  /* convert back to double  */
  array<double>^ db_XReal = (array<double>^) mw_X->ToVector(MWArrayComponent::Real)    ;
  array<double>^ db_XImag = gcnew array<double> (vectorSize) ;

  if (mw_X->IsComplex) {
    db_XImag = (array<double>^)mw_X->ToVector(MWArrayComponent::Imaginary);
  }
  else {
    // assign value of zero 
    Array::Clear(db_XImag, 0, db_XImag->Length) ;
  }

  /* print out */
  Console::WriteLine("Or print out in another way.") ;
  Console::WriteLine("Inverse Fast Fourier Transform of Y : " ) ;
  int i ;
  for (i=0; i<vectorSize; i++)  
  {
    Console::Write( db_XReal[i].ToString() +  " + " ) ;
    Console::Write( db_XImag[i].ToString() +  "i" + "\n" ) ;
  }

  Console::WriteLine("\n") ;
  MWArray::DisposeArray( (System::Object^) mw_X) ;
  MWArray::DisposeArray( (System::Object^) mw_Y) ; 

}

/* ***************************** */
void FastFourierTrans2D()  
{
  array<double,2>^ X = { {4  ,  3.2,  6.8,  9.1  }  ,
                        {-4 ,  1.2,  4.3,  5.4  }  ,
                        {2.2, -6.7,  8  ,  12.2 }  } ;
  int row = 3 ;
  int col = 4 ;
  int i, j ;

  /* declare mxArray variables */
  MWNumericArray^ mw_X = gcnew MWNumericArray (X) ;
  MWNumericArray^ mw_Y  ;

  /* call an implemental function */
  FFT^ objMatlab = gcnew FFT() ;
  mw_Y = (MWNumericArray^) objMatlab->myfft2(mw_X) ;
  Console::WriteLine("2-D Fast Fourier Transform of X : \n{0}", mw_Y) ;

  /* convert back to double  */
  array<double,2>^ db_YReal = gcnew array<double,2> (row, col) ;
  array<double,2>^ db_YImag = gcnew array<double,2> (row, col) ;

  db_YReal = (array<double,2>^) mw_Y->ToArray(MWArrayComponent::Real)    ;

  if (mw_Y->IsComplex) {
    db_YImag = (array<double,2>^)mw_Y->ToArray(MWArrayComponent::Imaginary);
  }
  else {
    // assign value of zero
    Array::Clear(db_YImag, 0, row*col) ;
  }

  /* print out */
  Console::WriteLine("Or print out in another way.") ;
  Console::WriteLine("2-D Fast Fourier Transform of X : ") ;

  for (i=0; i<row; i++)  
  {
    for (j=0; j<col; j++ ) 
    {
      Console::Write( db_YReal->GetValue(i,j)->ToString() + " + " );
      Console::Write( db_YImag->GetValue(i,j)->ToString() + "i" + "\t\t" ) ;
    }
    Console::WriteLine("\n") ;
  }
  Console::WriteLine("\n") ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_X) ;
  MWArray::DisposeArray( (System::Object^) mw_Y) ; 

}

/* **************************** */
void InverseFastFourierTrans2D()  
{
  array<double,2>^ YReal = { { 45.7000,  -16.9000,  -3.1000,  -16.9000 }  ,
                             { 11.8000,   -8.4806,  -0.7000,   16.9806 }  ,
                             { 11.8000,   16.9806,  -0.7000,  -8.4806  } };

  array<double,2>^ YImag = {{ 0     ,  29.0000,   0     , -29.0000 }  ,
                            { 7.6210,  -3.4849,   9.5263,   7.8151 }  ,
                            {-7.6210,  -7.8151,  -9.5263,   3.4849 }  };
  int row = 3 ;
  int col = 4 ;
  int i, j ;

  /* declare mxArray variables */
  MWNumericArray^ mw_X  ;
  MWNumericArray^ mw_Y = gcnew MWNumericArray(YReal, YImag) ;

  /* call an implemental function */
  FFT^ objMatlab = gcnew FFT() ;
  mw_X = (MWNumericArray^) objMatlab->myifft2(mw_Y) ;
  Console::WriteLine("Inverse 2-D Fast Fourier Transform of Y : \n{0}", mw_X ) ;

  /* convert back to double  */
  array<double,2>^ db_XReal = gcnew array<double,2> (row, col) ;
  array<double,2>^ db_XImag = gcnew array<double,2> (row, col) ;

  db_XReal = (array<double,2>^) mw_X->ToArray(MWArrayComponent::Real)    ;

  if (mw_X->IsComplex) {
    db_XImag = (array<double,2>^)mw_X->ToArray(MWArrayComponent::Imaginary);
  }
  else {
    // assign value of zero
    Array::Clear(db_XImag, 0, row*col) ;
  }

  /* print out */
  Console::WriteLine("Or print out in another way.") ;
  Console::WriteLine("Inverse 2-D Fast Fourier Transform of Y : " ) ;    

  for (i=0; i<row; i++)  
  {
    for (j=0; j<col; j++ ) 
    {
      Console::Write( db_XReal->GetValue(i,j)->ToString() +  " + " ) ;
      Console::Write( db_XImag->GetValue(i,j)->ToString() +  "i" + "\t\t" );
    }
    Console::WriteLine("\n") ;
  }
  Console::WriteLine("\n") ;

  /* free memory */
  MWArray::DisposeArray( (System::Object^) mw_X) ;
  MWArray::DisposeArray( (System::Object^) mw_Y) ; 

}
