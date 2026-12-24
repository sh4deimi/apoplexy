# CMake generated Testfile for 
# Source directory: /home/shadeimi/Software/apoplexy/qt
# Build directory: /home/shadeimi/Software/apoplexy/build/qt
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(leveldocument "/home/shadeimi/Software/apoplexy/build/qt/test-leveldocument")
set_tests_properties(leveldocument PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "/home/shadeimi/Software/apoplexy/build/qt/test-leveldocument" _BACKTRACE_TRIPLES "/home/shadeimi/Software/apoplexy/qt/CMakeLists.txt;47;add_test;/home/shadeimi/Software/apoplexy/qt/CMakeLists.txt;0;")
add_test(roomtileview "/home/shadeimi/Software/apoplexy/build/qt/test-roomtileview")
set_tests_properties(roomtileview PROPERTIES  ENVIRONMENT "QT_QPA_PLATFORM=offscreen" WORKING_DIRECTORY "/home/shadeimi/Software/apoplexy/qt/.." _CMAKE_TEST_BUILD_DEPENDS "/home/shadeimi/Software/apoplexy/build/qt/test-roomtileview" _BACKTRACE_TRIPLES "/home/shadeimi/Software/apoplexy/qt/CMakeLists.txt;57;add_test;/home/shadeimi/Software/apoplexy/qt/CMakeLists.txt;0;")
