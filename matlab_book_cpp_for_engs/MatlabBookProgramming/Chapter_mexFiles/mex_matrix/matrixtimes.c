/* matrixtimes.c */

#include <stdlib.h>
#include "mex.h"

/*
purpose : Writing the MEX function 
input   : . scalar
          . matrix

output  : . matrix
*/

void DoubleMatrixToDoubleVector(double **db_matrix, int row, int col, double *db_vector) 
{
int i, j, index ;
		for(j=0; j<col; j++)  {
			for(i=0; i<row; i++)  {
			  index  = j*row + i ;
                   	  db_vector[index]    = db_matrix [i][j] ;

			}
		}
}
/* **************************** */
void DoubleVectorToDoubleMatrix(double **db_matrix, int row, int col, double *db_vector)
{
int i, j, index ;

		for(j=0; j<col; j++)  {
			for(i=0; i<row; i++)  {
		       	  index  = j*row + i ;
 		      	  db_matrix [i][j] = db_vector[index] ;

			}
		}
}

/* **************************** */
/* **************************** */

void matrixtimes( double **x, int row, int col, double factor, double **y ) 
{
/* calculate y = x*k */
int i, j ;
	for (i=0; i<row; i++)  {
		for (j=0; j<col; j++)  {
                 y[i][j] = x[i][j]*factor ;

		}
	}
}
/* **************************** */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) 
{
/* procedure :
input prhs[0] --> vectorX --> matrixX --> call matrixtimes(..) get matrixY
              --> matrixY --> vectorY  --> output plhs[0]   */

int i ;
int     row ;
int     col ;

/* step 1  : declare double variables */	
	double **db_matrixY ;
	double **db_matrixX ;
	double  *db_vectorX ;
	double  *db_vectorY ;

	double  db_factor ;

/* step 2 :  assign value for input */
	db_vectorX = mxGetPr( prhs[0] ) ;

	row = mxGetM( prhs[0] ) ;
	col = mxGetN( prhs[0] ) ;

	db_factor  = mxGetScalar( prhs[1] ) ;

/* step 3 :  assign memory for matrix */ 
	db_matrixX = (double **)malloc( row * sizeof(double *) );
	db_matrixY = (double **)malloc( row * sizeof(double *) );

	for(i = 0; i < row; i++) {
	db_matrixX[i] = (double *)malloc( col * sizeof(double) );	
	db_matrixY[i] = (double *)malloc( col * sizeof(double) );	
	}

/* step 4 : transfer C vector to C matrix. The matrix is used as
            a buffer input in calling function matrixtimes */

	DoubleVectorToDoubleMatrix(db_matrixX, row, col, db_vectorX) ; 

/* step 5 : assign memory for return value */
	plhs[0] = mxCreateDoubleMatrix(row, col, mxREAL)	; 

/* step 6  : assign memory for output */
	db_vectorY = mxGetPr( plhs[0] ) ;

/* step 7  : Calculate the value of output */

	matrixtimes( db_matrixX, row, col, db_factor, db_matrixY ) ;

/* step 8: transfer back C matrix to C vector, 
          for db_vectorY=result in mex-file */

	DoubleMatrixToDoubleVector( db_matrixY, row, col, db_vectorY ) ;

/* free memory */

	for(i = 0; i < row; i++) {
	   free(db_matrixX[i]);
	   free(db_matrixY[i]);
	}

	free(db_matrixX);
	free(db_matrixY);

/*
Note: Matrixes db_matrixX and db_matrixY are used as the buffer variables.
      Therefore their memories are need to free after using.
*/

}
/* **************************** */