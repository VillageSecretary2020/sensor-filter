#ifndef ERROR_H
#define ERROR_H
#include "CommonDefs.h"
#include <string>

class Error {
public:
  Error() : code_(ErrorCode::SUCCESS), msg_("ok") {}
  Error(ErrorCode c, const std::string &m) : code_(c), msg_(m) {}
  ErrorCode code() const { return code_; }
  std::string msg() const { return msg_; }
  bool success() const { return code_ == ErrorCode::SUCCESS; }

private:
  ErrorCode code_;
  std::string msg_;
};
#endif