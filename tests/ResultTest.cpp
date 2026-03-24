#include "Result.h"

#include <gtest/gtest.h>

enum TestError {
    eNotFound, eInvalidInput, eDivideError
};

template <typename T>
using Result = ::Error::Result<T, TestError>;

TEST(ResultTest, ConstructWithValue){
    Result<int> res(10);

    ASSERT_TRUE(res.isOK());
    EXPECT_FALSE(res.isErr());
    EXPECT_TRUE(res);

    EXPECT_EQ(res.value(), 10);
}

TEST(ResultTest, ConstructWithError){
    Result<void> res = MAKE_ERROR(TestError::eInvalidInput, "Test");

    EXPECT_FALSE(res.isOK());
    EXPECT_TRUE(res.isErr());
    EXPECT_FALSE(res);

    EXPECT_EQ(res.error().ErrorCode, TestError::eInvalidInput);
    EXPECT_EQ(res.error().Message, "Test");
}

TEST(ResultTest, ValueAccessThrowsError){
    Result<int> res = MAKE_ERROR(TestError::eNotFound, "Test");

    EXPECT_ANY_THROW(res.value());
}

TEST(ResultTest, ErrorAccessThrowsOnValue){
    Result<int> res (5); 

    EXPECT_ANY_THROW(res.error());
}

TEST(ResultTest, ReferenceUsed){
    int x = 7;
    Result<int&> res(x);

    EXPECT_EQ(res.value(), 7);

    x = 5;

    EXPECT_EQ(res.value(), 5);
}

TEST(ResultTest, ConstAccess){
    const Result<int> res (5);

    EXPECT_EQ(res.value(), 5);
}

//void Tests
TEST(ResultVoidTest, DeafultIsOk){
    Result<void> res;

    EXPECT_TRUE(res.isOK());
    EXPECT_FALSE(res.isErr());
    EXPECT_TRUE(res);
}

TEST(ResultVoidTest, ConstructWithError){
    Result<void> res = MAKE_ERROR(TestError::eNotFound, "Test");

    EXPECT_TRUE(res.isErr());
    EXPECT_FALSE(res.isOK());
    EXPECT_FALSE(res);

    EXPECT_EQ(res.error().ErrorCode, TestError::eNotFound);
    EXPECT_EQ(res.error().Message, "Test");
}

TEST(ResultVoidTest, ErrorAccessThrowsError){
    Result<void> res;

    EXPECT_ANY_THROW(res.error());
}

Result<int> divide(int a, int b){
    if( b == 0 )
        return MAKE_ERROR(TestError::eDivideError, "Divided by 0");
    

    return a/b;
}

//noch return by move test? eig egal aber was weiß ich
TEST(ResultUsageTest, ReturnFromFunktionCorrectly){
    auto res = divide(10, 2);

    ASSERT_TRUE(res.isOK());
    EXPECT_EQ(res.value(), 5);
}
TEST(ResultUsageTest, ReturnFromFunktionError){
    auto res = divide(10, 0);

    ASSERT_FALSE(res);
    EXPECT_EQ(res.error().ErrorCode, TestError::eDivideError);
    EXPECT_EQ(res.error().Message, "Divided by 0");
}

//Error Value Tests

TEST(ErrorValueTest, make_error){
    auto err = MAKE_ERROR(TestError::eNotFound,
                          "Test");

    EXPECT_EQ(err.ErrorCode, TestError::eNotFound);
    EXPECT_EQ(err.Message, "Test");
    EXPECT_STREQ(err.Location.file, __FILE__);
    EXPECT_NE(err.Location.line, 0);
    EXPECT_NE(err.Location.function, "");
}

//Copy Error
TEST(ErrorValueTest, copyError){
    auto err = MAKE_ERROR(TestError::eNotFound, "Test");

    auto cpyErr = Error::copy_error(err);

    EXPECT_EQ(err.ErrorCode, cpyErr.ErrorCode);
    EXPECT_STREQ(err.Message.data(), cpyErr.Message.data());
    EXPECT_STREQ(err.Location.file, cpyErr.Location.file);
    EXPECT_STREQ(err.Location.function, cpyErr.Location.function);
    EXPECT_EQ(err.Location.line, err.Location.line);
}

Result<void> copyErrorTestMethod(){
    auto err = divide(10, 0);

    return Error::copy_error(err.error());
}

TEST(ErrorValueTest, copyErrorInMethodTEst){
    auto cpyErr = copyErrorTestMethod();
    auto err = divide(10, 0);


    ASSERT_TRUE(cpyErr.isErr());
    ASSERT_TRUE(err.isErr());
    EXPECT_EQ(err.error().ErrorCode, cpyErr.error().ErrorCode);
    EXPECT_STREQ(err.error().Message.data(), cpyErr.error().Message.data());
    EXPECT_STREQ(err.error().Location.file, cpyErr.error().Location.file);
    EXPECT_STREQ(err.error().Location.function, cpyErr.error().Location.function);
    EXPECT_EQ(err.error().Location.line, err.error().Location.line);

}

//Makro Tests
TEST(MAKE_ERROR_Makro, returnsErrorCorrectly){
    auto err = MAKE_ERROR(TestError::eInvalidInput, "Test");

    EXPECT_EQ(err.ErrorCode, TestError::eInvalidInput);
    EXPECT_STREQ(err.Message.c_str(), "Test");
}

TEST(MAKE_ERROR_FMT, returnsCorrectly){
    auto err = MAKE_ERROR_FMT(TestError::eInvalidInput, "Test ", 1, " what");

    EXPECT_EQ(err.ErrorCode, TestError::eInvalidInput);
    EXPECT_STREQ(err.Message.c_str(), "Test 1 what");
}

TEST(COPY_ERROR, copyCorrectly){
    auto err = MAKE_ERROR(TestError::eInvalidInput, "Test");

    auto errCpy = COPY_ERROR(err);

    EXPECT_EQ(err.ErrorCode, errCpy.ErrorCode);
    EXPECT_STREQ(errCpy.Message.c_str(), "Test");
}

TEST(COPY_ERROR, copyUsedInFunction){

}





