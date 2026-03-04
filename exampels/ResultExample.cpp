#include "Result.h"


enum ErrorCodes {
    BSP = 0, Test, Beispiel
};

#define MAKE_ERROR(code, msg) ::Error::make_error<ErrorCodes>(code, msg)

template <typename ReturnVal>
using Result = Error::Result<ReturnVal, ErrorCodes>;


Result<void> test(){

    return {};
}

Result<int> test1(){
    return 1;
}

int main(){
    auto err_or = test1();

    if( err_or.isErr() ){

    }

    auto res = test();

    if( err_or.isErr() ){

    }

    return 0;
}
