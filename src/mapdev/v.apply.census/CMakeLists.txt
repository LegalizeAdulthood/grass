add_library(grass-census-record STATIC census_record.cpp)
target_folder(grass-census-record "Vector")

include(CheckCXXSourceCompiles)
check_cxx_source_compiles([=[
    #include <cmath>
    int main()
    {
        return std::cyl_bessel_j(0.0L, 1.0L) > 0.0L ? 0 : 1;
    }
]=] HAVE_CYL_BESSEL_J)

add_library(grass-census-formula STATIC census_formula.cpp)
target_link_libraries(grass-census-formula PUBLIC grass-census-record)
if(HAVE_CYL_BESSEL_J)
    target_compile_definitions(grass-census-formula PRIVATE HAVE_CYL_BESSEL_J)
endif()
target_folder(grass-census-formula "Vector")
