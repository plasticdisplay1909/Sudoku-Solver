#include <sudoku.h>

#include <stdlib.h>                         // calloc(),free()
#include <string.h>                         // memcpy()

//  ======================================================================
/*  ----------          Private Helper Functions        ------------------
        Used only inside source file
        Other module cannot call them directly
*/
//  ======================================================================


/*  -------------           Board Dimension             -----------------
    Determine dimension of Sudoku sub-grid

    Parameter :
        n - Dimension
    
    Return :
        2,3,4   - For 2x2,3x3,4x4 board
        0       - Board is unsupported
*/
static int box_side(int n) {
    switch(n) {
        case 4: return 2;
        case 9: return 3;
        case 16: return 4;
    }
    return 0;
}

/*  -------------       Valid Row and Column Number     -----------------
    Checks whether row or column number is valid

    Parameters : 
        s - Pointer to Sudoku Board
        r - Row index
        c - Column index
    
    Returns : 
        true -> Board exist and coordinates are valid
        false -> Otherwise
    
    Valid Range : 
        0 <= row,col < n
*/
static bool in_range(const Sudoku *s,int r,int c) {
    return s && (r>=0 && r<s->n) && (c>=0 && c < s->n);
}
