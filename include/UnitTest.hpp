/**
 * @file UnitTest.hpp
 * @brief Top level header for UnitTest
 * @author Dominique LaSalle <dominique@solidlake.com>
 * Copyright 2015-2026, Dominique LaSalle
 * @version 1
 * @date 2015-08-22
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */



#pragma once


#include <stdexcept>
#include <exception>
#include <string>
#include <iostream>
#include <sstream>
#include <cmath>


/******************************************************************************
* CLASSES AND TYPES ***********************************************************
******************************************************************************/

namespace testutils 
{


volatile int _unittest_numberFailed = 0;
volatile int _unittest_numberPassed = 0;


namespace
{

template<typename T>
struct Actual
{
  T const& value;
};

template<typename T>
std::ostream& operator<<(
    std::ostream& stream,
    Actual<T> const & act)
{
  stream << "Actual: " << act.value;
  return stream;
}

template<typename T>
Actual<T> actual(T const & value)
{
  return Actual<T>{value};
}

template<typename T>
struct Expected 
{
  T const& value;
};

template<typename T>
std::ostream& operator<<(
    std::ostream& stream,
    Expected<T> const & exp)
{
  stream << "Expected: " << exp.value;
  return stream;
}


template<typename T>
Expected<T> expected(T const & value)
{
  return Expected<T>{value};
}

class TestFailed : public std::logic_error
{
  public:
    TestFailed(std::string const & str) :
        std::logic_error(str)
    {
      // do nothing
    }
};


class TestStream
{
  public:
    TestStream() :
      m_stream(),
      m_fail(false)
    {
      // do nothing
    }


    ~TestStream() noexcept(false)
    {
      if (m_fail) {
        // write new line
        std::cerr << std::endl;
        // throw our error
        throw TestFailed("Unit test failed.");
      }
    }


    std::ostream & test()
    {
      if (m_fail) {
        return std::cerr << "Test Failed: ";
      } else {
        return m_stream;
      }
    }


    std::ostream & testFail()
    {
      m_fail = true;

      return test();
    }


    std::ostream & testEqual(
        Actual<std::string> actual,
        Expected<std::string> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value.compare(expected.value) == 0);
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testEqual(
        Actual<A>  actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value == expected.value);
      }

      return test();
    }


    std::ostream & testNearEqual(
        Actual<double> actual,
        Expected<double> expected,
        double const ratio = 1e-6,
        double const buffer = 1e-9)
    {
      if (std::abs(actual.value - expected.value) <= buffer) {
        m_fail = false;
      } else if (-actual.value == expected.value) {
        m_fail = true;
      } else {
        double const diff = actual.value - expected.value;
        double const sum = actual.value + expected.value;
        m_fail = std::abs(diff/sum) >= ratio;
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testNotEqual(
        Actual<A> actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = (actual.value == expected.value);
      }

      return test();
    }


    std::ostream & testTrue(
        bool const pass)
    {
      if (!m_fail) {
        m_fail = !pass;
      }

      return test();
    }


    std::ostream & testFalse(
        bool const fail)
    {
      if (!m_fail) {
        m_fail = fail;
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testGreater(
        Actual<A> actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value > expected.value);
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testGreaterOrEqual(
        Actual<A> actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value >= expected.value);
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testLess(
        Actual<A> actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value < expected.value);
      }

      return test();
    }


    template<typename A, typename B>
    std::ostream & testLessOrEqual(
        Actual<A> actual,
        Expected<B> expected)
    {
      if (!m_fail) {
        m_fail = !(actual.value <= expected.value);
      }

      return test();
    }



  private:
    std::ostringstream m_stream;
    bool m_fail;
};


bool UnitTest(
    char const * name,
    void (*test)(void))
{
  try {
    test();
    std::cerr << "Test " << name << " PASSED." << std::endl;
    ++_unittest_numberPassed;
    return true;
  } catch (TestFailed const &) {
    std::cerr << "Test " << name << " FAILED." << std::endl;
    ++_unittest_numberFailed;
    return false;
  }
}

}


}


/******************************************************************************
* TESTS ***********************************************************************
******************************************************************************/


#define testFail() \
  testutils::TestStream().testFail() << "testFail() called at " << __LINE__ << \
      std::endl


#define testEqual(a,b) \
  testutils::TestStream().testEqual(a,b) << #a << ":'" << (a) \
      << "' != " << #b << ":'" << (b) << "' at " << __LINE__ << std::endl


#define testNotEqual(a,b) \
  testutils::TestStream().testNotEqual(a,b) << #a << ":'" << (a) \
      << "' == " << #b << ":'" << (b) << "' at " << __LINE__ << std::endl


#define testTrue(a) \
  testutils::TestStream().testTrue(a) << #a << "' is false at: " << __LINE__ \
      << std::endl


#define testFalse(a) \
  testutils::TestStream().testFalse(a) << #a << "' is true at: " << __LINE__ \
      << std::endl


#define testGreater(a,b) \
  testutils::TestStream().testGreater(a,b) << #a << ":'" << (a) << "' <= " << #b \
        << ":'" << (b) << "' at " << __LINE__ << std::endl


#define testGreaterOrEqual(a,b) \
  testutils::TestStream().testGreaterOrEqual(a,b) << #a << ":'" << (a) << "' < " << \
        #b << ":'" << (b) << "' at " << __LINE__ << std::endl


#define testLess(a,b) \
  testutils::TestStream().testLess(a,b) << #a << ":'" << (a) << "' >= " << #b << \
        ":'" << (b) << "' at " << __LINE__ << std::endl


#define testLessOrEqual(a,b) \
  testutils::TestStream().testLessOrEqual(a,b) << #a << ":'" << (a) << "' > " << #b \
        << ":'" << (b) << "' at " << __LINE__ << std::endl


#define testNearEqual(a, b, c, d) \
  testutils::TestStream().testNearEqual(a, b, c, d) << #a << ":'" << (a) \
      << "' != " << #b << ":'" << (b) << "' at " << __LINE__ << std::endl


#define UNITTEST(CLASS, TEST) \
  void _unittest_ ## CLASS ## _ ## TEST ## _func(void); \
  bool _unittest_ ## CLASS ## _ ## TEST ## _result = \
      testutils::UnitTest( \
          __FILE__":"#CLASS"->"#TEST, \
          _unittest_ ## CLASS ## _ ## TEST ## _func); \
  void _unittest_ ## CLASS ## _ ## TEST ## _func(void) \




/******************************************************************************
* MAIN ************************************************************************
******************************************************************************/


int main(
    int argc,
    char ** argv)
{
  // make sure we don't have any useless arguments
  if (argc > 1) {
    for (int i=1; i<argc; ++i) {
      std::cerr << "Unused parameter: " << argv[i] << std::endl;
    }
    return 2;
  }



  if (testutils::_unittest_numberPassed == 0 && \
      testutils::_unittest_numberFailed == 0) {
    std::cerr << "No tests run." << std::endl;
    return 3;
  }

  std::cout << testutils::_unittest_numberPassed << " tests passed." << \
      std::endl;
  std::cout << testutils::_unittest_numberFailed << " tests failed." << \
      std::endl;

  if (testutils::_unittest_numberFailed == 0) {
    return 0;
  } else {
    return 1;
  }
}
