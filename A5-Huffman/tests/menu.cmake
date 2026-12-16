string(RANDOM LENGTH 12 tag)
set(dir "${CMAKE_CURRENT_BINARY_DIR}/menu ${tag}")
if(EXISTS "${dir}")
  message(FATAL_ERROR "Test directory already exists")
endif()
file(MAKE_DIRECTORY "${dir}")
file(WRITE "${dir}/input" [=[bad
-1
9x
18446744073709551616
6
1
AAAABBC
a b.huf
5
a b.huf
8
65
2
18446744073709551615
5
missing
6
65
8
65
1
8
8
65
3
9
9
7
codes table.txt
4
a b.huf
output file.txt
2
output file.txt
file.huf
3
4194305
3
0
ABC
empty.huf
5
empty.huf
1
]=])
execute_process(COMMAND "${APP}" WORKING_DIRECTORY "${dir}"
    INPUT_FILE "${dir}/input" OUTPUT_VARIABLE log RESULT_VARIABLE rc TIMEOUT 20)
foreach(item "Invalid number" "Load an archive first" "Archive bytes: 44"
             "Cannot load archive" "Byte 65 frequency 4" "Byte 65 frequency 8"
             "Code table saved" "Decompressed" "Ratio: N/A" "End of input")
  string(FIND "${log}" "${item}" found)
  if(found EQUAL -1 OR NOT rc STREQUAL "0")
    message(FATAL_ERROR "Missing ${item}: ${log}")
  endif()
endforeach()
file(READ "${dir}/output file.txt" restored)
file(READ "${dir}/codes table.txt" table)
file(READ "${dir}/file.huf" archive HEX)
file(READ "${dir}/a b.huf" original HEX)
if(NOT restored STREQUAL "AAAABBC" OR NOT original STREQUAL archive OR NOT table MATCHES "0x41[\t]8")
  message(FATAL_ERROR "Menu output mismatch")
endif()
file(WRITE "${dir}/exit" "0\n")
execute_process(COMMAND "${APP}" INPUT_FILE "${dir}/exit" RESULT_VARIABLE rc TIMEOUT 3)
if(NOT rc STREQUAL "0")
  message(FATAL_ERROR "Menu exit failed")
endif()
file(REMOVE_RECURSE "${dir}")
