#ifndef GENERATOR_H
#define GENERATOR_H

#include <stdbool.h>
#include <stdint.h>

#include "sudoku.h"
#include "solver.h"
#include "difficulty.h"


// ======================================================================
//                      Generator Status Codes
// ======================================================================

//  Describes the result of a puzzle generation operation.
typedef enum {
    GEN_OK = 0,          // Puzzle generated successfully
    GEN_ERR_ARG,         // Invalid arguments or configuration
    GEN_ERR_NOMEM,       // Memory allocation failed
    GEN_ERR_ATTEMPTS     // Target difficulty not achieved within attempt limit
} GenStatus;


// ======================================================================
//                      Generator Configuration
// ======================================================================

/*  Controls Sudoku puzzle generation.

    Members:
        n - Board dimension (4, 9 or 16)
        target - Desired difficulty level
        seed - Random seed.Same seed and configuration should produce the same generated puzzle.
        min_clues - Minimum number of clues to retain 0 means automatically determined.
        max_attempts - Maximum generation retries. Default is 50.
        symmetric - If true, clues are removed in 180-degree rotationally symmetric pairs.

    Note:
        Configuration determines generation behaviour and reproducibility.
*/
typedef struct {
    int n;
    Difficulty target;
    uint32_t seed;
    int min_clues, max_attempts;
    bool symmetric;
} GeneratorConfig;

// ======================================================================
//                      Default Configuration
// ======================================================================

/*  Create default generator configuration.

    Parameters:
        n - Required board dimension (4, 9 or 16)

    Returns:
        Initialized GeneratorConfig.

    Default settings:
        - Target difficulty: implementation-defined default
        - Random seed: implementation-defined default
        - Minimum clues: automatic
        - Maximum attempts: 50
        - Symmetry: implementation-defined default
*/
GeneratorConfig generator_config_default(int n);

// ======================================================================
//                      Complete Solution Generation
// ======================================================================

#endif
