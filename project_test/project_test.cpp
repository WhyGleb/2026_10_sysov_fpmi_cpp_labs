#include "pch.h"
#include "CppUnitTest.h"
#include "D:\BSU\1k\OiMP\2026_10_sysov_fpmi_cpp_labs\laba2\algorithms.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ProjectTests
{
    TEST_CLASS(PrimeTests)
    {
    public:
        

        TEST_METHOD(Test_PrimeNumbers)
        {
            Assert::IsTrue(prov(2));
            Assert::IsTrue(prov(3));
            Assert::IsTrue(prov(7));
            Assert::IsTrue(prov(13));
            Assert::IsTrue(prov(31)); 
        }

        TEST_METHOD(Test_CompositeNumbers)
        {
            Assert::IsFalse(prov(4));
            Assert::IsFalse(prov(9)); 
            Assert::IsFalse(prov(15));
            Assert::IsFalse(prov(100));
        }

        TEST_METHOD(Test_BoundaryValues)
        {
            Assert::IsFalse(prov(0));  
            Assert::IsFalse(prov(1));  
            Assert::IsFalse(prov(-5)); 
        }
    };
}
