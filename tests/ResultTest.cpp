#include "Result.h"

#include <gtest/gtest.h>

enum TestError {
    eNotFound, eInvalidInput, eDivideError
};

template <typename T>
using Result = ::Error::Result<T, TestError>;
#define MAKE_ERROR(code, msg) ::Error::make_error<TestError>(code, msg)

TEST(ResultTest, ConstructWithValue){
    Result<int> res(10);

    ASSERT_TRUE(res.isOK());
    EXPECT_FALSE(res.isErr());
    EXPECT_TRUE(res);

    EXPECT_EQ(res.value(), 10);
}

TEST(ResultTest, ConstructWithError){
    Result<void> res = Error::make_error(TestError::eInvalidInput, "Test");

    EXPECT_FALSE(res.isOK());
    EXPECT_TRUE(res.isErr());
    EXPECT_FALSE(res);

    EXPECT_EQ(res.error().ErrorCode, TestError::eInvalidInput);
    EXPECT_EQ(res.error().Message, "Test");
}

TEST(ResultTest, ValueAccessThrowsError){
    Result<int> res = Error::make_error(TestError::eNotFound, "Test");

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
    Result<void> res = Error::make_error(TestError::eNotFound, "Test");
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
        return Error::make_error(TestError::eDivideError, "Divided by 0");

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
    auto err = Error::make_error(TestError::eNotFound, "Test");

    EXPECT_EQ(err.ErrorCode, TestError::eNotFound);
    EXPECT_EQ(err.Message, "Test");
    EXPECT_STREQ(err.Location.File, __FILE__);
    EXPECT_NE(err.Location.line, 0);
    EXPECT_NE(err.Location.Function, "");
}

//Copy Error
TEST(ErrorValueTest, copyError){
    auto err = Error::make_error(TestError::eNotFound, "Test");

    auto cpyErr = Error::copy_error(err);

    EXPECT_EQ(err.ErrorCode, cpyErr.ErrorCode);
    EXPECT_STREQ(err.Message.data(), cpyErr.Message.data());
    EXPECT_STREQ(err.Location.File, cpyErr.Location.File);
    EXPECT_STREQ(err.Location.Function, cpyErr.Location.Function);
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
    EXPECT_STREQ(err.error().Location.File, cpyErr.error().Location.File);
    EXPECT_STREQ(err.error().Location.Function, cpyErr.error().Location.Function);
    EXPECT_EQ(err.error().Location.line, err.error().Location.line);

}






