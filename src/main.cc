#include <clang-c/Index.h>
#include <iostream>
#include <string>

#include "google/protobuf/repeated_ptr_field.h"

namespace {

// Helper to convert CXString to std::string
std::string to_string(CXString s) {
  std::string r = clang_getCString(s);
  clang_disposeString(s);
  return r;
}

// Visitor callback
CXChildVisitResult visitor(CXCursor cursor, CXCursor parent,
                           CXClientData data) {
  CXCursorKind kind = clang_getCursorKind(cursor);

  if (kind == CXCursor_VarDecl || kind == CXCursor_ParmDecl) {
    std::string name = to_string(clang_getCursorSpelling(cursor));

    CXType t = clang_getCursorType(cursor);
    t = clang_getCanonicalType(t);
    std::string type = to_string(clang_getTypeSpelling(t));

    CXSourceLocation loc = clang_getCursorLocation(cursor);

    CXFile file;
    unsigned int line;
    unsigned int col;
    unsigned int offset;
    clang_getFileLocation(loc, &file, &line, &col, &offset);

    std::cout << "Variable: " << name << "\tType: " << type
              << "\tLocation: " << to_string(clang_getFileName(file)) << ":"
              << line << ":" << col << "\n";
  }

  return CXChildVisit_Recurse;
}

}  // namespace

int main(int argc, char* argv[]) {
  static constexpr char kFileName[] =
      "/Users/cknittel/Documents/VSCode/auto_rename/src/main.cc";

  CXIndex index = clang_createIndex(0, 0);

#define DIR "/Users/cknittel/Documents/VSCode/auto_rename/"

  static constexpr size_t kNumArgs = 50;
  const char* args[kNumArgs] = {
    "-xc++",
    "-std=c++17",
    "-stdlib=libc++",
    "-MD",
    "-MF",
    DIR "bazel-out/darwin_arm64-fastbuild/bin/src/_objs/main/main.d",
    "-iquote",
    DIR ".",
    "-iquote",
    DIR "bazel-out/darwin_arm64-fastbuild/bin",
    "-iquote",
    DIR "external/llvm-project+",
    "-iquote",
    DIR "bazel-out/darwin_arm64-fastbuild/bin/external/llvm-project+",
    "-iquote",
    DIR "external/protobuf+",
    "-iquote",
    DIR "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+",
    "-iquote",
    DIR "external/abseil-cpp+",
    "-iquote",
    DIR "bazel-out/darwin_arm64-fastbuild/bin/external/abseil-cpp+",
    "-iquote",
    DIR "external/bazel_tools",
    "-iquote",
    DIR "bazel-out/darwin_arm64-fastbuild/bin/external/bazel_tools",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/llvm-project+/clang/"
    "_virtual_includes/libclang",
    "-isystem",
    DIR "external/llvm-project+/llvm/include",
    "-isystem",
    DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/llvm-project+/llvm/include",
    "--sysroot=/Applications/Xcode.app/Contents/Developer/Platforms/"
    "MacOSX.platform/Developer/SDKs/MacOSX15.5.sdk",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/llvm-project+/clang/"
    "_virtual_includes/libclang",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/protobuf_lite",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/arena",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/arena_align",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/port",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/os_macros",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/stubs/_virtual_includes/lite",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/arena_allocation_policy",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/arena_cleanup",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/internal_visibility",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/string_block",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/endian",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/micro_string",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/_virtual_includes/varint_shuffle",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/io/_virtual_includes/io",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/src/google/"
    "protobuf/io/_virtual_includes/io_win32",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/third_party/"
    "utf8_range/_virtual_includes/utf8_validity",
    "-I" DIR
    "bazel-out/darwin_arm64-fastbuild/bin/external/protobuf+/third_party/"
    "utf8_range/_virtual_includes/utf8_range",
  };

  // Parse the translation unit
  CXTranslationUnit tu;
  auto error =
      clang_parseTranslationUnit2(index, kFileName, args, kNumArgs, nullptr, 0,
                                  CXTranslationUnit_None, &tu);

  if (error != CXError_Success) {
    std::cerr << "Failed to parse: " << kFileName << ": " << error << "\n";
    return 1;
  }

  CXCursor root = clang_getTranslationUnitCursor(tu);

  // Visit all AST nodes
  clang_visitChildren(root, visitor, nullptr);

  clang_disposeTranslationUnit(tu);
  clang_disposeIndex(index);

  google::protobuf::RepeatedPtrField<std::string> field;
  static_assert(sizeof(field) == 16);
  (void) field;

  return 0;
}
