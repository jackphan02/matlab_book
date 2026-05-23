/* mysquare.c */

#include "mex.h"
double mysquare(double x)
{
	double y = x*x ;
	return y ;	
}

/* ************************* */ 
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
/* declare double variables */	
	double *db_py ;
	double  db_x ;

/* assign value for input */
	db_x = mxGetScalar( prhs[0] ) ;

/* assign memory for return value */
	plhs[0] = mxCreateDoubleMatrix(1, 1, mxREAL)	; 

/* assign memory for output */
	db_py = mxGetPr( plhs[0] ) ;

/* assign value for output */
	*db_py = mysquare( db_x ) ;

}