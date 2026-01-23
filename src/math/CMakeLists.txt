add_library(math_lib STATIC math_util.cpp
        matrix_algebra.cpp
        ../../include/matrix_algebra.h
        runtime_structures.cpp
        ../../include/runtime_structures.h
        numerical_lin_alg.cpp
        ../../include/numerical_lin_alg.h)
target_include_directories(math_lib PUBLIC ../../include)