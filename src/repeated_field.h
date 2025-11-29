#include <iostream>

namespace proto2 {

template <typename Element>
class RepeatedField {
 public:
  void Print() const {
    std::cout << "This is a repeated field" << std::endl;
  }

 private:
  Element* elements_ = nullptr;
};

}  // namespace proto2
