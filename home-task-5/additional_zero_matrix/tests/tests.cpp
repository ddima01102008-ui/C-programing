#include <gtest/gtest.h>

#include <cstdio>
#include <cstdlib>
#include <set>
#include <sstream>
#include <string>

#include "matrix.h"

// Every test gets a matrix with no zeros: cell (i, j) holds i * COLS + j + 1,
// so each value is unique and a wrong cell is easy to spot.
class ZeroRowsColsTest : public ::testing::Test {
protected:
    int m[ROWS][COLS];
    int original[ROWS][COLS];

    void SetUp() override
    {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                m[i][j] = i * COLS + j + 1;
            }
        }
    }

    // Puts zeros at the given cells and remembers the matrix before the call.
    void put_zeros(std::initializer_list<std::pair<int, int>> cells)
    {
        for (const auto &cell : cells) {
            m[cell.first][cell.second] = 0;
        }
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                original[i][j] = m[i][j];
            }
        }
    }

    // Checks that exactly the given rows and columns are zero and every
    // other cell keeps its original value.
    void expect_zeroed(const std::set<int> &rows, const std::set<int> &cols)
    {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                bool zeroed = rows.count(i) > 0 || cols.count(j) > 0;
                int expected = zeroed ? 0 : original[i][j];
                EXPECT_EQ(m[i][j], expected) << "at (" << i << ", " << j << ")";
            }
        }
    }

    int count_zeros() const
    {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                count += (m[i][j] == 0);
            }
        }
        return count;
    }
};

// ---------------- zero_rows_cols ----------------

TEST_F(ZeroRowsColsTest, NoZerosLeavesMatrixUnchanged)
{
    put_zeros({});
    zero_rows_cols(m);
    expect_zeroed({}, {});
    EXPECT_EQ(count_zeros(), 0);
}

TEST_F(ZeroRowsColsTest, OneZeroClearsItsRowAndColumn)
{
    put_zeros({{4, 6}});
    zero_rows_cols(m);
    expect_zeroed({4}, {6});
}

// One zero must give exactly one row + one column of zeros, not a cascade.
TEST_F(ZeroRowsColsTest, NewZerosDoNotCascade)
{
    put_zeros({{4, 6}});
    zero_rows_cols(m);
    EXPECT_EQ(count_zeros(), ROWS + COLS - 1);
}

TEST_F(ZeroRowsColsTest, SeveralZerosInSameRow)
{
    put_zeros({{3, 1}, {3, 5}, {3, 8}});
    zero_rows_cols(m);
    expect_zeroed({3}, {1, 5, 8});
}

TEST_F(ZeroRowsColsTest, SeveralZerosInSameColumn)
{
    put_zeros({{0, 2}, {5, 2}, {9, 2}});
    zero_rows_cols(m);
    expect_zeroed({0, 5, 9}, {2});
}

TEST_F(ZeroRowsColsTest, ZeroInTopLeftCorner)
{
    put_zeros({{0, 0}});
    zero_rows_cols(m);
    expect_zeroed({0}, {0});
}

TEST_F(ZeroRowsColsTest, ZeroInBottomRightCorner)
{
    put_zeros({{ROWS - 1, COLS - 1}});
    zero_rows_cols(m);
    expect_zeroed({ROWS - 1}, {COLS - 1});
}

TEST_F(ZeroRowsColsTest, ZerosInDifferentRowsAndColumns)
{
    put_zeros({{1, 7}, {8, 3}});
    zero_rows_cols(m);
    expect_zeroed({1, 8}, {7, 3});
}

// ---------------- init_matrix / print_matrix ----------------

TEST(InitMatrix, ValuesAreInRange)
{
    int m[ROWS][COLS];
    srand(12345);
    for (int run = 0; run < 100; run++) {
        init_matrix(m);
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                ASSERT_GE(m[i][j], MIN_VALUE);
                ASSERT_LE(m[i][j], MAX_VALUE);
            }
        }
    }
}

TEST(PrintMatrix, PrintsAlignedRows)
{
    int m[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            m[i][j] = (i + j) % 2 == 0 ? 0 : MAX_VALUE;
        }
    }

    ::testing::internal::CaptureStdout();
    print_matrix(m);
    std::string out = ::testing::internal::GetCapturedStdout();

    std::istringstream lines(out);
    std::string line;
    int line_count = 0;
    while (std::getline(lines, line)) {
        EXPECT_EQ(line.size(), static_cast<size_t>(COLS * CELL_WIDTH)) << line;
        line_count++;
    }
    EXPECT_EQ(line_count, ROWS);
    EXPECT_EQ(out.substr(0, 2 * CELL_WIDTH), "   0 100");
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
