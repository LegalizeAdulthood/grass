add_library(grass-sites-cdhc STATIC
    dcmp.cpp enormp.cpp normp.cpp xinormal.cpp as66.cpp as241.cpp)
target_include_directories(grass-sites-cdhc PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-sites-cdhc "Sites")
target_sources(grass-sites-cdhc PRIVATE
    omnibus.cpp
    geary.cpp
    extreme.cpp
    dagstndn.cpp
    kotz.cpp
)
target_sources(grass-sites-cdhc PRIVATE
    dmax.cpp
    kuiprsvn.cpp
    watsonun.cpp
    durbins.cpp
    andrsndn.cpp
    cvmw2n.cpp
    ksn.cpp
    chisqn.cpp
)
target_sources(grass-sites-cdhc PRIVATE
    dmaxe.cpp
    kuiprsve.cpp
    watsonue.cpp
    andrsnde.cpp
    cvmw2e.cpp
    kse.cpp
    chisqe.cpp
)
target_sources(grass-sites-cdhc PRIVATE
    shapiro1.cpp
    shapiro2.cpp
    shapiroe.cpp
    weisberg.cpp
)
target_sources(grass-sites-cdhc PRIVATE
    as177.cpp
    as181.cpp
    royston.cpp
)
