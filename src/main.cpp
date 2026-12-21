#include <TInterpreter.h>
#include <TROOT.h>
#include <TSystem.h>
#include <iostream>
#include <string>

// Fixed-width escapes keep arbitrary argument bytes inside the C++ literal.
static std::string literal(const char* value) {
  std::string result = "\"";
  while (*value) {
    unsigned char c = *value++;
    result += '\\';
    result += char('0' + (c >> 6));
    result += char('0' + ((c >> 3) & 7));
    result += char('0' + (c & 7));
  }
  return result + '"';
}

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: flo macro.C [string ...] or flo 'macro.C(...)'\n";
    return 2;
  }
  for (const char* path : {CLING_PATHS}) gInterpreter->AddIncludePath(path);
  for (const char* library : {CORRECTION_LIB, CALCULATOR_LIB}) {
    if (gSystem->Load(library) < 0) return 1;
  }
  std::string call = argv[1];
  if (argc > 2) {
    if (call.find('(') != std::string::npos) {
      std::cerr << "Pass arguments either inside the expression or separately.\n";
      return 2;
    }
    // Keep argument strings out of ROOT's SplitAclicMode filename parser.
    if (gROOT->LoadMacro(argv[1]) < 0) return 1;
    call = gSystem->BaseName(argv[1]);
    call = call.substr(0, call.rfind('.'));
    call += '(';
    for (int i = 2; i < argc; ++i) {
      if (i > 2) call += ',';
      call += literal(argv[i]);
    }
    call += ");";
  }
  int error = 0;
  if (argc > 2) gROOT->ProcessLineSync(call.c_str(), &error);
  else gROOT->Macro(call.c_str(), &error);
  return error ? 1 : 0;
}
