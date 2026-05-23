// Example.cpp : main project file.

#include "stdafx.h"

using namespace System;
using namespace System::IO ;
using namespace System::Runtime::InteropServices ;
using namespace System::Collections ;

using namespace MathWorks::MATLAB::NET::Arrays ;
using namespace MathWorks::MATLAB::NET::Utility ;

using namespace RandomNumberNameSpace ;

void UniformRandom_vector()  ;
void UniformRandom_vector2() ;
void UniformRandom_matrix()  ;
void UniformRandom_matrix2() ;
void NormalRandom_vector()   ;
void NormalRandom_vector2()  ;
void NormalRandom_matrix()   ;
void NormalRandom_matrix2()  ;

static void PrintVector(array<double>^ vector) ;
static void PrintMatrix(array<double,2>^ matrix) ;

int main(array<System::String ^> ^args)
{   
  Console::WriteLine("Random Number") ;  
  Console::WriteLine() ;
  Console::WriteLine("1. Vector of uniform random number from 0 to 1") ;
  UniformRandom_vector() ;

  Console::WriteLine() ;
  Console::WriteLine("2. Vector of uniform random numbers from a to b ") ;
  UniformRandom_vector2() ;

  Console::WriteLine() ;
  Console::WriteLine("3. Matrix of random numbers") ;
  UniformRandom_matrix() ;

  Console::WriteLine() ;
  Console::WriteLine("4. Matrix of random numbers from a to b") ;
  UniformRandom_matrix2() ;
  
  Console::WriteLine() ;
  Console::WriteLine("5. Vector of normal random number") ;
  NormalRandom_vector() ;

  Console::WriteLine() ;
  Console::WriteLine("6. Vector of normal random number with mean and variance") ;
  NormalRandom_vector2() ;

  Console::WriteLine() ;
  Console::WriteLine("7. Matrix of normal random number") ;
  NormalRandom_matrix() ;
  
  Console::WriteLine() ;
  Console::WriteLine("8. Matrix of normal random number with mean and variance") ;
  NormalRandom_matrix2() ;

  return 0;
}

/* **************************** */
void UniformRandom_vector()  
{
  int row = 1 ;
  int col = 5 ;
  
  MWNumericArray^ uniformRandVector ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;
   
  RandomNumber^ objMatlab = gcnew RandomNumber() ;      
  uniformRandVector = (MWNumericArray^) objMatlab->myrand(mw_row, mw_col);

  Console::WriteLine("Uniform random numbers from 0 to 1:");
  Console::WriteLine(uniformRandVector);

  // Or convert back to double 
  Console::WriteLine("Or print out in another way.") ;
  array<double>^ db_uniformRandVector = (array<double>^)uniformRandVector->ToVector(
                                                      MWArrayComponent::Real) ;
  Console::WriteLine() ;
  PrintVector(db_uniformRandVector) ;
       
  // Free memory
  MWArray::DisposeArray( (System::Object^) uniformRandVector ) ;

}  

/*  *********************************** */
void UniformRandom_vector2()  
{
  double a = 2.0	;
  double b = 18.0	;

  int row = 1 ;
  int col = 6 ;
  int i ;
        
  // Get random numbers in [0, 1] 
  MWNumericArray^ uniformRandVector ;

  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;         
  uniformRandVector = (MWNumericArray^) objMatlab->myrand(mw_row, mw_col);
    
  // Convert back to double 
  array<double>^ db_uniformRandVector = (array<double>^)uniformRandVector->ToVector(
                                                         MWArrayComponent::Real) ;
  
  Console::WriteLine() ;
  Console::WriteLine("Uniform random numbers from a=2 to b=18 : ") ;

  double aVal ;
  for (i=0; i<db_uniformRandVector.Length; i++)  {
    aVal = a + (b-a)*db_uniformRandVector[i] ;
    Console::WriteLine( aVal.ToString() ) ;
  }

  // Free memory        
  MWArray::DisposeArray( (System::Object^) uniformRandVector ) ;

}

/* ************************************* */
void UniformRandom_matrix()  
{
  int row = 8 ;
  int col = 5 ;

  MWNumericArray^ mw_uniformRandMatrix ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;
  mw_uniformRandMatrix = (MWNumericArray^)objMatlab->myrand(mw_row, mw_col);

  Console::WriteLine("The matrix of uniform random numbers from 0 to 1 :" ) ;
  Console::WriteLine(mw_uniformRandMatrix);
  
  // Or convert back to  double 
  Console::WriteLine("Or print out in another way.") ;
  array<double,2>^ db_uniformRandMatrix = (array<double,2>^)mw_uniformRandMatrix->ToArray(
                                                            MWArrayComponent::Real) ;
  Console::WriteLine() ;
  PrintMatrix(db_uniformRandMatrix) ;

  // Free memory
  MWArray::DisposeArray( (System::Object^)  mw_uniformRandMatrix) ;

}

/* ********************************* */
void UniformRandom_matrix2()  
{
  int row = 8 ;
  int col = 5 ;
  int i, j ;

  double a = 4.0  ;
  double b = 17.0 ;

  MWNumericArray^ mw_uniformRandMatrix ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  // Get matrix of random number from 0 to 1
  RandomNumber^ objMatlab = gcnew RandomNumber() ;
  mw_uniformRandMatrix = (MWNumericArray^)objMatlab->myrand(mw_row, mw_col);

  // Convert to double
  array<double,2>^ db_uniformRandMatrix = (array<double,2>^)mw_uniformRandMatrix->ToArray(
                                                            MWArrayComponent::Real) ;

  // Print out 
  Console::WriteLine() ;
  Console::WriteLine("The matrix of uniform random numbers from a=4.0 to b=17.0:") ;

  for (i=0; i<row; i++)  {
    for (j=0; j<col; j++)  {
      Console::WriteLine( a + (b-a)*db_uniformRandMatrix[i,j] + "\t");
    }
    Console::WriteLine() ;
  }

  Console::WriteLine() ;

  // Free memory
  MWArray::DisposeArray( (System::Object^) mw_uniformRandMatrix ) ;

}

/* ********************************* */
void NormalRandom_vector()  
{
  int row = 1 ;
  int col = 5 ;

  MWNumericArray^ mw_normalRandVector ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;      
  mw_normalRandVector = (MWNumericArray^)objMatlab->myrandn(mw_row, mw_col) ;

  Console::WriteLine("Normal random numbers :") ;
  Console::WriteLine(mw_normalRandVector) ;

  // Or convert back to double  
  array<double>^ db_normalRandVector = (array<double>^)mw_normalRandVector->ToVector(
                                                             MWArrayComponent::Real) ;
  Console::WriteLine() ;
  PrintVector(db_normalRandVector) ;

  // Free memory
  MWArray::DisposeArray( (System::Object^) mw_normalRandVector ) ;
}

/* **************************** */
void NormalRandom_vector2()  
{
  /* Generate a vector of normal random numbers at 
   particular mean and variance */
  int row = 1 ;
  int col = 5 ;

  double mean_mu  = 0.56 ;
  double variance = 0.12 ;
  int i ;

  MWNumericArray^ mw_normalRandVector ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;
  mw_normalRandVector = (MWNumericArray^)objMatlab->myrandn(mw_row, mw_col) ;

  // Convert to double
  array<double>^ db_normalRandVector = (array<double>^)mw_normalRandVector->ToVector(
                                                             MWArrayComponent::Real) ;

  double standard_deviation = Math::Sqrt(variance) ;

  // Print out 
  Console::WriteLine("Normal random numbers with mean = 0.56 and variance = 0.12 :") ;
  
  double aVal ;
  for (i=0; i<col; i++)  {
    aVal = mean_mu + standard_deviation*db_normalRandVector[i] ;
    Console::WriteLine(aVal.ToString() + "\t") ;
  }

  Console::WriteLine() ;

  // Free memory
  MWArray::DisposeArray( (System::Object^) mw_normalRandVector ) ;

}

/* ************************************* */
void NormalRandom_matrix()  
{
  int row = 8 ;
  int col = 5 ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;

  MWNumericArray^ mw_normalRandMatrix ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  // Get matrix of random number from 0 to 1
  mw_normalRandMatrix = (MWNumericArray^)objMatlab->myrandn(mw_row, mw_col);

  Console::WriteLine(mw_normalRandMatrix) ;

  // Or convert to double
  array<double,2>^ db_normalRandMatrix = (array<double,2>^)mw_normalRandMatrix->ToArray(
                                                            MWArrayComponent::Real) ;
  Console::WriteLine() ;
  Console::WriteLine("Or print out in another way.") ;
  PrintMatrix(db_normalRandMatrix) ;

  // Free memory
  MWArray::DisposeArray( (System::Object^) mw_normalRandMatrix ) ;

}

/* **************************** */
void NormalRandom_matrix2()  
{
  int row = 8 ;
  int col = 5 ;
  int i, j ;

  double mean_mu  = 0.56 ;
  double variance = 0.12 ;

  double standard_deviation = Math::Sqrt(variance) ;

  RandomNumber^ objMatlab = gcnew RandomNumber() ;

  MWNumericArray^ mw_normalRandMatrix ;
  MWNumericArray^ mw_row = gcnew MWNumericArray(row) ;
  MWNumericArray^ mw_col = gcnew MWNumericArray(col) ;

  // Get matrix of normal random number 
  mw_normalRandMatrix = (MWNumericArray^)objMatlab->myrandn(mw_row, mw_col);

  // Convert to double
  array<double,2>^ db_normalRandMatrix = (array<double,2>^)mw_normalRandMatrix->ToArray(
                                                           MWArrayComponent::Real);

  // Print out 
  Console::WriteLine() ;
  Console::WriteLine("The matrix of normal random numbers ");
  Console::WriteLine("at specified mean and variance" );

  for (i=0; i<row; i++)  {
    for (j=0; j<col; j++)  {

      double aVal = mean_mu + standard_deviation*db_normalRandMatrix[i,j] ;
      Console::WriteLine( aVal.ToString() ) ;
    }     
    Console::WriteLine() ;
  }
    
  Console::WriteLine() ;

  // Free memory
  MWArray::DisposeArray( (System::Object^) mw_normalRandMatrix ) ;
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
/* ******************************** */
/* ******************************** */
/* ******************************** */
