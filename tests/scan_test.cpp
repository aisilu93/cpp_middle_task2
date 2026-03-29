#include <gtest/gtest.h>
#include <type_traits>

#include "scan.hpp"

TEST(ScanTest, EmptyFormatModifier) {
    auto result = stdx::scan<std::string>("qwerty", "{}");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().message,"Unsupported typename for the conversion specifier.");
}

TEST(ScanTest, EmptyInput) {
    auto result = stdx::scan<std::int32_t>("", "{%d}");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().message,"Input or format is empty.");
}

TEST(ScanTest, ManyTypesWithFormatError) {
    auto result = stdx::scan<int32_t,uint32_t,double,std::string>(
        "Integer -123, unsigned 123, double 123.456 and string test", "Integer {%d}, {%u}, double {%f} and string {%s}");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().message,"Unsuccessful scan.");
}

TEST(ScanTest, IntOverflow) {
    auto result = stdx::scan<std::int8_t>("10000", "{%d}");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().message,"Number is out of range.");
}

TEST(ScanTest, NegativeUint) {
    auto result = stdx::scan<std::uint8_t>("-10000", "{%u}");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().message,"Unsuccessful scan.");
}

TEST(ScanTest, Int64) {
    auto result = stdx::scan<int64_t>("int64 1234567", "int64 {%d}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_cvref_t<T>,int64_t>));
    EXPECT_EQ(std::get<0>(result->values()),1234567);
}

TEST(ScanTest, Uint64) {
    auto result = stdx::scan<uint64_t>("uint64 5000000", "uint64 {%u}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_cvref_t<T>,uint64_t>));
    EXPECT_EQ(std::get<0>(result->values()),5000000);
}

TEST(ScanTest, Float) {
    auto result = stdx::scan<float>("float 123.456", "float {%f}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_cvref_t<T>,float>));
    EXPECT_FLOAT_EQ(std::get<0>(result->values()),123.456);
}

TEST(ScanTest, String_view) {
    auto result = stdx::scan<std::string_view>("sview hello", "sview {%s}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_cvref_t<T>,std::string_view>));
    EXPECT_EQ(std::get<0>(result->values()),"hello");
}

TEST(ScanTest, ManyTypes) {
    auto result = stdx::scan<int32_t,uint32_t,double,std::string>(
        "Integer -123, unsigned 123, double 123.456 and string test", "Integer {%d}, unsigned {%u}, double {%f} and string {%s}");
    EXPECT_EQ(std::get<0>(result->values()),-123);
    EXPECT_EQ(std::get<1>(result->values()),123);
    EXPECT_DOUBLE_EQ(std::get<2>(result->values()),123.456);
    EXPECT_EQ(std::get<3>(result->values()), "test");
}

TEST(ScanTest, ConstInt32) {
    auto result = stdx::scan<const int32_t>("const int32 12345", "const int32 {%d}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_reference_t<T>,const int32_t>));
    EXPECT_EQ(std::get<0>(result->values()),12345);
}

TEST(ScanTest, VolatileInt32) {
    auto result = stdx::scan<volatile int32_t>("volatile int32 12345", "volatile int32 {%d}");
    using T=decltype(std::get<0>(result->values()));
    EXPECT_TRUE((std::is_same_v<std::remove_reference_t<T>,volatile int32_t>));
    EXPECT_EQ(std::get<0>(result->values()),12345);
}