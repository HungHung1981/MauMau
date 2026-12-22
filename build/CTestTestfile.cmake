# CMake generated Testfile for 
# Source directory: F:/MauMau
# Build directory: F:/MauMau/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(tests "F:/MauMau/build/Debug/Mau-MauTests.exe")
  set_tests_properties(tests PROPERTIES  _BACKTRACE_TRIPLES "F:/MauMau/CMakeLists.txt;74;add_test;F:/MauMau/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(tests "F:/MauMau/build/Release/Mau-MauTests.exe")
  set_tests_properties(tests PROPERTIES  _BACKTRACE_TRIPLES "F:/MauMau/CMakeLists.txt;74;add_test;F:/MauMau/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(tests "F:/MauMau/build/MinSizeRel/Mau-MauTests.exe")
  set_tests_properties(tests PROPERTIES  _BACKTRACE_TRIPLES "F:/MauMau/CMakeLists.txt;74;add_test;F:/MauMau/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(tests "F:/MauMau/build/RelWithDebInfo/Mau-MauTests.exe")
  set_tests_properties(tests PROPERTIES  _BACKTRACE_TRIPLES "F:/MauMau/CMakeLists.txt;74;add_test;F:/MauMau/CMakeLists.txt;0;")
else()
  add_test(tests NOT_AVAILABLE)
endif()
