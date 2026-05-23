/* vectortimes.c */
#include "mex.h"

void vectortimes( double *x, int vectorSize, double factor, double *y ) {

/* calculate y = k*x   */
int i ;

	for (i=0; i<vectorSize; i++)  {
		y[i] = x[i]*factor ;
	}
}

/* ****************************** */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
/* step 1  : declare double variables */
	double *db_vectorY ;
	double *db_vectorX ;

	double  db_factor ;
	int     vectorSize ;

/* step 2  : assign value for input */
	db_vectorX = mxGetPr( prhs[0] ) ;
	db_factor  = mxGetScalar( prhs[1] ) ;
	vectorSize = mxGetN( prhs[0] ) ;

/* step 3  : assign memory for return value */
	plhs[0] = mxCreateDoubleMatrix(1, vectorSize, mxREAL)	; 

/* step 4  : assign memory for output */
	db_vectorY = mxGetPr( plhs[0] ) ;

/* step 5  : assign value for output */
	vectortimes( db_vectorX, vectorSize, db_factor, db_vectorY ) ;

}