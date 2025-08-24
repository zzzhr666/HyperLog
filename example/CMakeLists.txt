
add_executable(decode_example decode_example.cpp)


target_link_libraries(decode_example PRIVATE logger decoder protobuf::libprotobuf protobuf::libprotobuf-lite zlibstatic)