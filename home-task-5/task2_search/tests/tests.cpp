#include <gtest/gtest.h>

#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "search.h"

// Sorts a copy with bubble_sort() and returns it.
static std::vector<int> sorted_by_bubble(std::vector<int> values)
{
    bubble_sort(values.data(), values.size());
    return values;
}

// The same array sorted by std::sort, the reference result.
static std::vector<int> sorted_by_std(std::vector<int> values)
{
    std::sort(values.begin(), values.end());
    return values;
}

// ---------------- bubble_sort ----------------

TEST(BubbleSort, RandomArray)
{
    srand(2026);
    for (int run = 0; run < 50; run++) {
        std::vector<int> values(10);
        fill_random(values.data(), values.size(), -1000, 1000);
        EXPECT_EQ(sorted_by_bubble(values), sorted_by_std(values));
    }
}

TEST(BubbleSort, AlreadySorted)
{
    std::vector<int> values{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    EXPECT_EQ(sorted_by_bubble(values), values);
}

TEST(BubbleSort, ReverseSorted)
{
    EXPECT_EQ(sorted_by_bubble({10, 9, 8, 7, 6, 5, 4, 3, 2, 1}),
              (std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}));
}

TEST(BubbleSort, Duplicates)
{
    EXPECT_EQ(sorted_by_bubble({5, 3, 5, 1, 3, 5, 1, 1}),
              (std::vector<int>{1, 1, 1, 3, 3, 5, 5, 5}));
}

TEST(BubbleSort, AllEqual)
{
    std::vector<int> values(10, 7);
    EXPECT_EQ(sorted_by_bubble(values), values);
}

TEST(BubbleSort, NegativeNumbers)
{
    EXPECT_EQ(sorted_by_bubble({3, -1, 0, -50, 25, -7}),
              (std::vector<int>{-50, -7, -1, 0, 3, 25}));
}

TEST(BubbleSort, IntLimits)
{
    EXPECT_EQ(sorted_by_bubble({INT_MAX, 0, INT_MIN, -1}),
              (std::vector<int>{INT_MIN, -1, 0, INT_MAX}));
}

TEST(BubbleSort, SingleElement)
{
    EXPECT_EQ(sorted_by_bubble({42}), (std::vector<int>{42}));
}

TEST(BubbleSort, TwoElements)
{
    EXPECT_EQ(sorted_by_bubble({2, 1}), (std::vector<int>{1, 2}));
}

TEST(BubbleSort, EmptyArrayIsSafe)
{
    bubble_sort(nullptr, 0);
    SUCCEED();
}

// ---------------- binary_search_loop ----------------

class BinarySearchTest : public ::testing::Test {
protected:
    std::vector<int> a{-20, -5, 0, 3, 8, 13, 21, 34, 55, 89};

    int find(int value) const
    {
        return binary_search_loop(a.data(), a.size(), value);
    }
};

TEST_F(BinarySearchTest, ValueAtFirstPosition)
{
    EXPECT_EQ(find(-20), 0);
}

TEST_F(BinarySearchTest, ValueInTheMiddle)
{
    EXPECT_EQ(find(8), 4);
    EXPECT_EQ(find(13), 5);
}

TEST_F(BinarySearchTest, ValueAtLastPosition)
{
    EXPECT_EQ(find(89), 9);
}

TEST_F(BinarySearchTest, EveryElementIsFound)
{
    for (size_t i = 0; i < a.size(); i++) {
        EXPECT_EQ(find(a[i]), static_cast<int>(i)) << "value " << a[i];
    }
}

TEST_F(BinarySearchTest, MissingValueBetweenElements)
{
    EXPECT_EQ(find(4), NOT_FOUND);
    EXPECT_EQ(find(-4), NOT_FOUND);
    EXPECT_EQ(find(56), NOT_FOUND);
}

TEST_F(BinarySearchTest, ValueSmallerThanMin)
{
    EXPECT_EQ(find(-21), NOT_FOUND);
    EXPECT_EQ(find(INT_MIN), NOT_FOUND);
}

TEST_F(BinarySearchTest, ValueLargerThanMax)
{
    EXPECT_EQ(find(90), NOT_FOUND);
    EXPECT_EQ(find(INT_MAX), NOT_FOUND);
}

// With duplicates any index of an equal element is correct.
TEST(BinarySearch, ArrayWithDuplicates)
{
    std::vector<int> a{1, 2, 2, 2, 2, 5, 7, 7, 9, 9};
    for (int value : {1, 2, 5, 7, 9}) {
        int idx = binary_search_loop(a.data(), a.size(), value);
        ASSERT_NE(idx, NOT_FOUND) << "value " << value;
        EXPECT_EQ(a[idx], value);
    }
    EXPECT_EQ(binary_search_loop(a.data(), a.size(), 3), NOT_FOUND);
}

TEST(BinarySearch, AllEqual)
{
    std::vector<int> a(10, 4);
    int idx = binary_search_loop(a.data(), a.size(), 4);
    ASSERT_NE(idx, NOT_FOUND);
    EXPECT_EQ(a[idx], 4);
    EXPECT_EQ(binary_search_loop(a.data(), a.size(), 3), NOT_FOUND);
    EXPECT_EQ(binary_search_loop(a.data(), a.size(), 5), NOT_FOUND);
}

TEST(BinarySearch, SingleElement)
{
    int a[] = {7};
    EXPECT_EQ(binary_search_loop(a, 1, 7), 0);
    EXPECT_EQ(binary_search_loop(a, 1, 6), NOT_FOUND);
    EXPECT_EQ(binary_search_loop(a, 1, 8), NOT_FOUND);
}

TEST(BinarySearch, EmptyArray)
{
    EXPECT_EQ(binary_search_loop(nullptr, 0, 1), NOT_FOUND);
}

// Sort + search together, the way main() uses them.
TEST(BinarySearch, FindsEveryValueAfterBubbleSort)
{
    srand(7);
    std::vector<int> values(10);
    fill_random(values.data(), values.size(), 0, 99);
    std::vector<int> original = values;
    bubble_sort(values.data(), values.size());
    for (int v : original) {
        int idx = binary_search_loop(values.data(), values.size(), v);
        ASSERT_NE(idx, NOT_FOUND) << "value " << v;
        EXPECT_EQ(values[idx], v);
    }
}

// ---------------- fill_random / print_array ----------------

TEST(FillRandom, ValuesAreInRange)
{
    srand(1);
    std::vector<int> values(1000);
    fill_random(values.data(), values.size(), -5, 5);
    for (int v : values) {
        ASSERT_GE(v, -5);
        ASSERT_LE(v, 5);
    }
    // 1000 draws from 11 values: both ends should show up.
    EXPECT_NE(std::find(values.begin(), values.end(), -5), values.end());
    EXPECT_NE(std::find(values.begin(), values.end(), 5), values.end());
}

TEST(PrintArray, SpaceSeparatedWithNewline)
{
    int a[] = {3, -1, 20};
    ::testing::internal::CaptureStdout();
    print_array(a, 3);
    EXPECT_EQ(::testing::internal::GetCapturedStdout(), "3 -1 20\n");
}

TEST(PrintArray, EmptyArrayPrintsNewline)
{
    ::testing::internal::CaptureStdout();
    print_array(nullptr, 0);
    EXPECT_EQ(::testing::internal::GetCapturedStdout(), "\n");
}

// The assignment's sample output prints this line after the run.
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    if (result == 0) {
        printf("All tests passed successfully.\n");
    }
    return result;
}
