cc_binary(
    name = "main",
    srcs = ["main.cc"],
    deps = [
        ":repeated_field",
        "@llvm-project//clang:libclang",
        "@llvm-project//llvm:Support",
        "@protobuf//:protobuf_lite",
    ]
)

cc_library(
    name = "repeated_field",
    hdrs = ["repeated_field.h"],
)
