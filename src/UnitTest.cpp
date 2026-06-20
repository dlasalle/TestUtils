/**
 * @file UnitTest.cpp
 * @brief Top level header for UnitTest
 * @author Dominique LaSalle <dominique@solidlake.com>
 * Copyright 2026, Dominique LaSalle
 * @version 1
 * @date 2026-06-07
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


#include "UnitTest.hpp"

#include <vector>


namespace testutils 
{

class TestRegistry
{
  public:
  static TestRegistry& instance()
  {
    static TestRegistry registry;
    return registry;
  }

  TestRegistry() :
    m_num_passed(0),
    m_num_failed(0),
    m_test_cases()
  {
  }
      

  void add(
      std::string const& name,
      std::function<void()> test)
  {
    m_test_cases.emplace_back(name, test);
  }

  void run()
  {
    for (TestCase const& test_case : m_test_cases) {
      try {
        test_case.test();
        ++m_num_passed;
      } catch (TestFailed const&) {
        std::cerr << "Test " << test_case.name << " FAILED." << std::endl;
        ++m_num_failed;
      } catch (std::exception const& e) {
        std::cerr << "Test " << test_case.name <<
            " FAILED with exception '" << e.what() << "'." << std::endl;
        ++m_num_failed;
      }
    }
  }

  int64_t get_num_passed() const
  {
    return m_num_passed;
  }

  int64_t get_num_failed() const
  {
    return m_num_failed;
  }

  int64_t get_num_run() const
  {
    return get_num_passed()+get_num_failed();
  }

  bool has_run_tests() const
  {
    return get_num_run() > 0;
  }

  bool are_all_passing() const
  {
    return get_num_failed() == 0;
  }

  private:
  struct TestCase
  {
    TestCase(
        std::string const& name,
        std::function<void()> test) :
      name(name),
      test(test)
    {
    }

    std::string name;
    std::function<void()> test;
  };

  int64_t m_num_passed;
  int64_t m_num_failed;

  std::vector<TestCase> m_test_cases;
};


TestAdder::TestAdder(
  std::string const& name,
  std::function<void()> test)
{
  TestRegistry::instance().add(name, test);
}

}

/******************************************************************************
* MAIN ************************************************************************
******************************************************************************/


int main(
    int const argc,
    char ** const argv)
{
  // make sure we don't have any useless arguments
  if (argc > 1) {
    for (int i=1; i<argc; ++i) {
      std::cerr << "Unused parameter: " << argv[i] << std::endl;
    }
    return 2;
  }

  auto registry = testutils::TestRegistry::instance();

  registry.run();

  if (registry.has_run_tests()) {
    std::cerr << "No tests run." << std::endl;
    return 3;
  }

  std::cout << registry.get_num_passed() << " tests passed." << std::endl;
  std::cout << registry.get_num_failed() << " tests failed." << std::endl;

  if (registry.are_all_passing()) {
    return 0;
  } else {
    return 1;
  }
}
