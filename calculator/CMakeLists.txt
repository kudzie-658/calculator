# CMakeList.txt : CMake project for calculator, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (calculator "calculator.cpp" "calculator.hpp" "expression_evaluator.hpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET calculator PROPERTY CXX_STANDARD 23)
endif()

# TODO: Add tests and install targets if needed.
