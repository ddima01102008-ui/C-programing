#include <gtest/gtest.h>

#include <climits>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "vector.h"

// Reads the elements of a Vector into a std::vector for easy comparison.
static std::vector<int> items(const Vector *v)
{
    return std::vector<int>(v->data, v->data + v->size);
}

// Every test gets `v`; TearDown always destroys it, even after a failed ASSERT.
class VectorTest : public ::testing::Test {
protected:
    Vector *v = nullptr;

    void TearDown() override
    {
        if (v) {
            v->destroy(v);
        }
    }

    void fill(std::initializer_list<int> values)
    {
        for (int x : values) {
            v->push_back(v, x);
        }
    }
};

// ---------------- create_vector ----------------

TEST_F(VectorTest, CreateAllocatesDoubleCapacity)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(v->size, 0);
    EXPECT_EQ(v->capacity, 10);
    EXPECT_NE(v->data, nullptr);
}

TEST_F(VectorTest, CreateSetsAllFunctionPointers)
{
    v = create_vector(1);
    ASSERT_NE(v, nullptr);
    EXPECT_NE(v->push_back, nullptr);
    EXPECT_NE(v->pop_back, nullptr);
    EXPECT_NE(v->get_size, nullptr);
    EXPECT_NE(v->get_capacity, nullptr);
    EXPECT_NE(v->clear, nullptr);
    EXPECT_NE(v->print, nullptr);
    EXPECT_NE(v->destroy, nullptr);
    EXPECT_NE(v->copy, nullptr);
    EXPECT_NE(v->find_index, nullptr);
    EXPECT_NE(v->insert, nullptr);
    EXPECT_NE(v->remove_item, nullptr);
    EXPECT_NE(v->sort, nullptr);
    EXPECT_NE(v->subvector, nullptr);
}

TEST_F(VectorTest, CreateZeroGivesUsableVector)
{
    v = create_vector(0);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(v->capacity, 1);
    v->push_back(v, 7);
    v->push_back(v, 8);
    EXPECT_EQ(items(v), (std::vector<int>{7, 8}));
    EXPECT_EQ(v->capacity, 2);
}

TEST(CreateVector, NegativeOrTooLargeReturnsNull)
{
    EXPECT_EQ(create_vector(-1), nullptr);
    EXPECT_EQ(create_vector(INT_MIN), nullptr);
    EXPECT_EQ(create_vector(INT_MAX), nullptr); // 2 * n would overflow int
}

// ---------------- push_back ----------------

TEST_F(VectorTest, PushReallocatesOnlyWhenFull)
{
    v = create_vector(2); // capacity 4
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3, 4});
    EXPECT_EQ(v->capacity, 4);
    v->push_back(v, 5);
    EXPECT_EQ(v->capacity, 8);
    EXPECT_EQ(items(v), (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST_F(VectorTest, PushDoublesCapacityRepeatedly)
{
    v = create_vector(1); // capacity 2
    ASSERT_NE(v, nullptr);
    std::vector<int> expected;
    for (int i = 0; i < 100; i++) {
        v->push_back(v, i * 3);
        expected.push_back(i * 3);
    }
    EXPECT_EQ(v->size, 100);
    EXPECT_EQ(v->capacity, 128); // 2 -> 4 -> ... -> 128
    EXPECT_EQ(items(v), expected);
}

TEST_F(VectorTest, AssignmentExampleCapacity8)
{
    v = create_vector(4);
    ASSERT_NE(v, nullptr);
    fill({10, 20, 30, 40, 50});
    EXPECT_EQ(v->get_size(v), 5);
    EXPECT_EQ(v->get_capacity(v), 8);
}

// ---------------- pop_back ----------------

TEST_F(VectorTest, PopRemovesLastElement)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({10, 20, 30, 40, 50});
    v->pop_back(v);
    EXPECT_EQ(items(v), (std::vector<int>{10, 20, 30, 40}));
    EXPECT_EQ(v->capacity, 10);
}

TEST_F(VectorTest, PopOnEmptyIsNoOp)
{
    v = create_vector(3);
    ASSERT_NE(v, nullptr);
    v->pop_back(v);
    EXPECT_EQ(v->size, 0);
    EXPECT_EQ(v->capacity, 6);
}

TEST_F(VectorTest, PopShrinksCapacity20To10AtQuarter)
{
    v = create_vector(10); // capacity 20
    ASSERT_NE(v, nullptr);
    fill({0, 1, 2, 3, 4, 5});
    v->pop_back(v); // size 5 == 20 / 4
    EXPECT_EQ(v->size, 5);
    EXPECT_EQ(v->capacity, 10);
    EXPECT_EQ(items(v), (std::vector<int>{0, 1, 2, 3, 4}));
}

TEST_F(VectorTest, PopDoesNotShrinkAboveQuarter)
{
    v = create_vector(10); // capacity 20
    ASSERT_NE(v, nullptr);
    fill({0, 1, 2, 3, 4, 5, 6});
    v->pop_back(v); // size 6 > 5
    EXPECT_EQ(v->capacity, 20);
}

TEST_F(VectorTest, PopNeverShrinksBelowOne)
{
    v = create_vector(1); // capacity 2
    ASSERT_NE(v, nullptr);
    v->push_back(v, 1);
    v->pop_back(v);
    EXPECT_EQ(v->capacity, 1);
    v->push_back(v, 2);
    v->pop_back(v);
    EXPECT_EQ(v->capacity, 1);
    v->push_back(v, 3);
    EXPECT_EQ(items(v), (std::vector<int>{3}));
}

TEST_F(VectorTest, PushPopAtBoundaryDoesNotThrash)
{
    v = create_vector(2); // capacity 4
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3, 4});
    for (int i = 0; i < 10; i++) {
        v->push_back(v, 5); // grows to 8 once
        EXPECT_EQ(v->capacity, 8);
        v->pop_back(v); // size 4 > 8 / 4: no shrink
        EXPECT_EQ(v->capacity, 8);
    }
}

// ---------------- get_size / get_capacity ----------------

TEST_F(VectorTest, GettersTrackSizeAndCapacity)
{
    v = create_vector(1);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(v->get_size(v), 0);
    EXPECT_EQ(v->get_capacity(v), 2);
    fill({1, 2, 3});
    EXPECT_EQ(v->get_size(v), 3);
    EXPECT_EQ(v->get_capacity(v), 4);
    EXPECT_EQ(v->get_size(nullptr), 0);
    EXPECT_EQ(v->get_capacity(nullptr), 0);
}

// ---------------- clear ----------------

TEST_F(VectorTest, ClearFreesElementsKeepsCapacity)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3});
    v->clear(v);
    EXPECT_EQ(v->get_size(v), 0);
    EXPECT_EQ(v->get_capacity(v), 10);
    EXPECT_EQ(v->data, nullptr);
}

TEST_F(VectorTest, PushAfterClearReallocates)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3});
    v->clear(v);
    fill({7, 8});
    EXPECT_EQ(items(v), (std::vector<int>{7, 8}));
    EXPECT_EQ(v->capacity, 4);
}

TEST_F(VectorTest, ClearTwiceAndOperationsOnClearedVector)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    fill({1, 2});
    v->clear(v);
    v->clear(v);
    v->pop_back(v);
    v->remove_item(v, 0);
    EXPECT_EQ(v->find_index(v, 1), -1);
    v->sort(v);
    EXPECT_EQ(v->size, 0);
    EXPECT_EQ(v->capacity, 4);
    v->insert(v, 0, 9);
    EXPECT_EQ(items(v), (std::vector<int>{9}));
}

// ---------------- print ----------------

static std::string printed(const Vector *v)
{
    ::testing::internal::CaptureStdout();
    v->print(v);
    fflush(stdout);
    return ::testing::internal::GetCapturedStdout();
}

TEST_F(VectorTest, PrintSeparatesWithSpaces)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({10, 20, 30, 40, 50});
    EXPECT_EQ(printed(v), "10 20 30 40 50\n");
}

TEST_F(VectorTest, PrintEmptySingleAndNegative)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(printed(v), "\n");
    v->push_back(v, -7);
    EXPECT_EQ(printed(v), "-7\n");
    v->push_back(v, INT_MIN);
    EXPECT_EQ(printed(v), "-7 -2147483648\n");
    v->clear(v);
    EXPECT_EQ(printed(v), "\n");
}

// ---------------- destroy ----------------

TEST(Destroy, FreesVectorAndAcceptsNull)
{
    Vector *v = create_vector(3);
    ASSERT_NE(v, nullptr);
    v->push_back(v, 1);
    void (*destroy)(Vector *) = v->destroy;
    destroy(nullptr); // no crash
    destroy(v);       // valgrind checks that nothing leaks

    Vector *cleared = create_vector(3);
    ASSERT_NE(cleared, nullptr);
    cleared->clear(cleared);
    cleared->destroy(cleared); // data == NULL is fine
}

// ---------------- copy ----------------

TEST_F(VectorTest, CopyIsDeepAndIndependent)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3});
    Vector *c = v->copy(v);
    ASSERT_NE(c, nullptr);
    EXPECT_NE(c->data, v->data);
    EXPECT_EQ(c->size, 3);
    EXPECT_EQ(c->capacity, 10);
    EXPECT_EQ(items(c), items(v));

    c->data[0] = 100;
    c->push_back(c, 4);
    v->pop_back(v);
    EXPECT_EQ(items(v), (std::vector<int>{1, 2}));
    EXPECT_EQ(items(c), (std::vector<int>{100, 2, 3, 4}));
    c->destroy(c);
}

TEST_F(VectorTest, CopyOfEmptyAndClearedVector)
{
    v = create_vector(3);
    ASSERT_NE(v, nullptr);
    Vector *c = v->copy(v);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->size, 0);
    EXPECT_EQ(c->capacity, 6);
    c->destroy(c);

    v->push_back(v, 1);
    v->clear(v);
    c = v->copy(v);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->size, 0);
    EXPECT_EQ(c->capacity, 6);
    c->push_back(c, 5);
    EXPECT_EQ(items(c), (std::vector<int>{5}));
    c->destroy(c);
    EXPECT_EQ(v->copy(nullptr), nullptr);
}

// ---------------- find_index ----------------

TEST_F(VectorTest, FindIndexReturnsFirstOccurrenceOrMinusOne)
{
    v = create_vector(4);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(v->find_index(v, 1), -1);
    fill({5, 7, 5, -3});
    EXPECT_EQ(v->find_index(v, 5), 0);
    EXPECT_EQ(v->find_index(v, 7), 1);
    EXPECT_EQ(v->find_index(v, -3), 3);
    EXPECT_EQ(v->find_index(v, 42), -1);
}

// ---------------- insert ----------------

TEST_F(VectorTest, InsertAtBeginningMiddleEnd)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({2, 4});
    v->insert(v, 0, 1); // beginning
    v->insert(v, 2, 3); // middle
    v->insert(v, 4, 5); // end: pos == size appends
    EXPECT_EQ(items(v), (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST_F(VectorTest, InsertIntoEmptyAndGrowsWhenFull)
{
    v = create_vector(1); // capacity 2
    ASSERT_NE(v, nullptr);
    v->insert(v, 0, 2);
    v->insert(v, 0, 1);
    EXPECT_EQ(v->capacity, 2);
    v->insert(v, 1, 9);
    EXPECT_EQ(v->capacity, 4);
    EXPECT_EQ(items(v), (std::vector<int>{1, 9, 2}));
}

TEST_F(VectorTest, InsertInvalidPositionIgnored)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    fill({1, 2});
    v->insert(v, 3, 9);          // size + 1
    v->insert(v, (size_t)-1, 9); // huge
    EXPECT_EQ(items(v), (std::vector<int>{1, 2}));
    EXPECT_EQ(v->capacity, 4);
}

// ---------------- remove_item ----------------

TEST_F(VectorTest, RemoveAtBeginningMiddleEnd)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3, 4, 5});
    v->remove_item(v, 0); // beginning
    EXPECT_EQ(items(v), (std::vector<int>{2, 3, 4, 5}));
    v->remove_item(v, 1); // middle
    EXPECT_EQ(items(v), (std::vector<int>{2, 4, 5}));
    v->remove_item(v, 2); // end
    EXPECT_EQ(items(v), (std::vector<int>{2, 4}));
}

TEST_F(VectorTest, RemoveInvalidPositionIgnored)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    v->remove_item(v, 0); // empty vector
    fill({1, 2});
    v->remove_item(v, 2); // pos == size
    v->remove_item(v, (size_t)-1);
    EXPECT_EQ(items(v), (std::vector<int>{1, 2}));
}

TEST_F(VectorTest, RemoveShrinksLikePopBack)
{
    v = create_vector(10); // capacity 20
    ASSERT_NE(v, nullptr);
    fill({0, 1, 2, 3, 4, 5});
    v->remove_item(v, 0); // size 5 == 20 / 4
    EXPECT_EQ(v->capacity, 10);
    EXPECT_EQ(items(v), (std::vector<int>{1, 2, 3, 4, 5}));
}

// ---------------- sort ----------------

TEST_F(VectorTest, SortWithNegativesDuplicatesAndExtremes)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({5, -1, INT_MAX, 3, -1, INT_MIN, 0, 5});
    v->sort(v);
    EXPECT_EQ(items(v), (std::vector<int>{INT_MIN, -1, -1, 0, 3, 5, 5, INT_MAX}));
}

TEST_F(VectorTest, SortEmptySingleAndSorted)
{
    v = create_vector(3);
    ASSERT_NE(v, nullptr);
    v->sort(v);
    EXPECT_EQ(v->size, 0);
    v->push_back(v, 4);
    v->sort(v);
    EXPECT_EQ(items(v), (std::vector<int>{4}));
    fill({5, 6});
    v->sort(v);
    EXPECT_EQ(items(v), (std::vector<int>{4, 5, 6}));
}

// ---------------- subvector ----------------

TEST_F(VectorTest, SubvectorHalfOpenRange)
{
    v = create_vector(5);
    ASSERT_NE(v, nullptr);
    fill({10, 20, 30, 40, 50});
    Vector *s = v->subvector(v, 1, 4);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(items(s), (std::vector<int>{20, 30, 40}));
    s->data[0] = 0; // independent of the source
    EXPECT_EQ(v->data[1], 20);
    s->destroy(s);

    s = v->subvector(v, 0, 5);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(items(s), items(v));
    s->destroy(s);
}

TEST_F(VectorTest, SubvectorEmptyRange)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    fill({1, 2});
    Vector *s = v->subvector(v, 1, 1);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(s->size, 0);
    s->push_back(s, 3); // usable
    EXPECT_EQ(items(s), (std::vector<int>{3}));
    s->destroy(s);
}

TEST_F(VectorTest, SubvectorInvalidRangeReturnsNull)
{
    v = create_vector(3);
    ASSERT_NE(v, nullptr);
    fill({1, 2, 3});
    EXPECT_EQ(v->subvector(v, 2, 1), nullptr); // start > end
    EXPECT_EQ(v->subvector(v, 0, 4), nullptr); // end > size
    EXPECT_EQ(v->subvector(v, 4, 4), nullptr);
    EXPECT_EQ(v->subvector(nullptr, 0, 0), nullptr);
}

// ---------------- Task 2: files ----------------

class FileTest : public VectorTest {
protected:
    std::string path;

    void SetUp() override
    {
        const auto *info = ::testing::UnitTest::GetInstance()->current_test_info();
        path = ::testing::TempDir() + "c_vector_" + info->name() + ".txt";
    }

    void TearDown() override
    {
        std::remove(path.c_str());
        VectorTest::TearDown();
    }

    void write(const std::string &content)
    {
        std::ofstream out(path, std::ios::binary);
        out << content;
    }

    std::string read()
    {
        std::ifstream in(path, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }
};

TEST_F(FileTest, RoundTripRestoresElementsAndCapacity)
{
    v = create_vector(10); // capacity 20, not 2 * size
    ASSERT_NE(v, nullptr);
    fill({INT_MAX, -5, 0, INT_MIN, 42});
    ASSERT_EQ(dump_vector_to_file(v, path.c_str()), 0);

    Vector *loaded = create_vector_from_file(path.c_str());
    ASSERT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->size, 5);
    EXPECT_EQ(loaded->capacity, 20);
    EXPECT_EQ(items(loaded), items(v));
    loaded->push_back(loaded, 1); // methods are bound
    EXPECT_EQ(loaded->get_size(loaded), 6);
    loaded->destroy(loaded);
}

TEST_F(FileTest, ExactFileFormat)
{
    v = create_vector(2);
    ASSERT_NE(v, nullptr);
    fill({10, -20, 30});
    ASSERT_EQ(dump_vector_to_file(v, path.c_str()), 0);
    EXPECT_EQ(read(), "VECTOR\ncapacity 4\nsize 3\n10 -20 30\n");
}

TEST_F(FileTest, RoundTripEmptyAndClearedVector)
{
    v = create_vector(3);
    ASSERT_NE(v, nullptr);
    fill({1, 2});
    v->clear(v); // data == NULL, capacity 6
    ASSERT_EQ(dump_vector_to_file(v, path.c_str()), 0);
    EXPECT_EQ(read(), "VECTOR\ncapacity 6\nsize 0\n\n");

    Vector *loaded = create_vector_from_file(path.c_str());
    ASSERT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->size, 0);
    EXPECT_EQ(loaded->capacity, 6);
    loaded->destroy(loaded);
}

TEST_F(FileTest, ExtraWhitespaceIsAccepted)
{
    write("  VECTOR \r\n\tcapacity   5\n\nsize 3\n 1\n  2\t3  \n\n");
    Vector *loaded = create_vector_from_file(path.c_str());
    ASSERT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->capacity, 5);
    EXPECT_EQ(items(loaded), (std::vector<int>{1, 2, 3}));
    loaded->destroy(loaded);
}

TEST(FileLoad, MissingFileOrNullNameReturnsNull)
{
    EXPECT_EQ(create_vector_from_file(nullptr), nullptr);
    EXPECT_EQ(create_vector_from_file("/nonexistent_dir/no_such_file.txt"), nullptr);
}

// Each malformed file must give NULL (valgrind proves nothing leaks on these paths).
struct BadFile {
    const char *name;
    const char *content;
};

// Readable failure messages instead of "16-byte object <...>".
static void PrintTo(const BadFile &bad, std::ostream *os)
{
    *os << bad.name;
}

class InvalidFileTest : public ::testing::TestWithParam<BadFile> {
protected:
    std::string path;

    void SetUp() override
    {
        path = ::testing::TempDir() + "c_vector_bad_" + GetParam().name + ".txt";
        std::ofstream out(path, std::ios::binary);
        out << GetParam().content;
    }

    void TearDown() override { std::remove(path.c_str()); }
};

TEST_P(InvalidFileTest, ReturnsNull)
{
    EXPECT_EQ(create_vector_from_file(path.c_str()), nullptr);
}

INSTANTIATE_TEST_SUITE_P(
    AllCases, InvalidFileTest,
    ::testing::Values(
        BadFile{"empty_file", ""},
        BadFile{"wrong_header", "VEKTOR\ncapacity 4\nsize 1\n1\n"},
        BadFile{"lowercase_header", "vector\ncapacity 4\nsize 1\n1\n"},
        BadFile{"missing_capacity_key", "VECTOR\n4\nsize 1\n1\n"},
        BadFile{"missing_capacity_value", "VECTOR\ncapacity\nsize 1\n1\n"},
        BadFile{"missing_size", "VECTOR\ncapacity 4\n"},
        BadFile{"missing_size_value", "VECTOR\ncapacity 4\nsize\n"},
        BadFile{"fields_swapped", "VECTOR\nsize 1\ncapacity 4\n1\n"},
        BadFile{"capacity_zero", "VECTOR\ncapacity 0\nsize 0\n\n"},
        BadFile{"capacity_negative", "VECTOR\ncapacity -4\nsize 0\n\n"},
        BadFile{"size_negative", "VECTOR\ncapacity 4\nsize -1\n\n"},
        BadFile{"size_above_capacity", "VECTOR\ncapacity 2\nsize 3\n1 2 3\n"},
        BadFile{"too_few_elements", "VECTOR\ncapacity 4\nsize 3\n1 2\n"},
        BadFile{"non_numeric_element", "VECTOR\ncapacity 4\nsize 2\n1 abc\n"},
        BadFile{"partly_numeric_element", "VECTOR\ncapacity 4\nsize 2\n1 2x\n"},
        BadFile{"float_element", "VECTOR\ncapacity 4\nsize 1\n1.5\n"},
        BadFile{"non_numeric_capacity", "VECTOR\ncapacity four\nsize 1\n1\n"},
        BadFile{"element_overflow", "VECTOR\ncapacity 4\nsize 1\n2147483648\n"},
        BadFile{"element_underflow", "VECTOR\ncapacity 4\nsize 1\n-2147483649\n"},
        BadFile{"capacity_overflow", "VECTOR\ncapacity 99999999999\nsize 1\n1\n"},
        BadFile{"overlong_token", "VECTOR\ncapacity 4\nsize 2\n"
                                  "0000000000000000000000000000000000000001 2\n"},
        BadFile{"trailing_number", "VECTOR\ncapacity 4\nsize 2\n1 2 3\n"},
        BadFile{"trailing_garbage", "VECTOR\ncapacity 4\nsize 2\n1 2\nend\n"}),
    [](const ::testing::TestParamInfo<BadFile> &info) { return std::string(info.param.name); });

TEST_F(FileTest, DumpRejectsNullArguments)
{
    v = create_vector(1);
    ASSERT_NE(v, nullptr);
    EXPECT_EQ(dump_vector_to_file(nullptr, path.c_str()), -1);
    EXPECT_EQ(dump_vector_to_file(v, nullptr), -1);
}

TEST_F(FileTest, DumpFailsOnUnopenablePath)
{
    v = create_vector(1);
    ASSERT_NE(v, nullptr);
    v->push_back(v, 1);
    EXPECT_EQ(dump_vector_to_file(v, "/nonexistent_dir/out.txt"), -1);
    EXPECT_EQ(dump_vector_to_file(v, ::testing::TempDir().c_str()), -1); // a directory
}

TEST_F(FileTest, DumpFailsWhenWriteFails)
{
    v = create_vector(1);
    ASSERT_NE(v, nullptr);
    v->push_back(v, 1);
    // /dev/full accepts open() but every write fails with ENOSPC.
    std::ifstream probe("/dev/full");
    if (!probe.good()) {
        GTEST_SKIP() << "/dev/full is not available";
    }
    EXPECT_EQ(dump_vector_to_file(v, "/dev/full"), -1);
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
