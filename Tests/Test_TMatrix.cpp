#include "pch.h"

#ifdef TMATRIX_TESTS
#include "../LabMatrix/TMatrix.h"
// Унаследованные от TMathVector методы

TEST(TMatrixInherited, SizeAndCapacityReflectRows) {
  TMatrix<double> m(3, 4);

  EXPECT_EQ(m.size(), 3);
  EXPECT_GE(m.capacity(), 3);
}

TEST(TMatrixInherited, EqualityAndInequalityOperators) {
  // operator== и operator!= унаследованы и сравнивают вектор векторов
  // поэлементно
  TMatrix<double> m1 = {{1.0, 2.0}, {3.0, 4.0}};
  TMatrix<double> m2 = {{1.0, 2.0}, {3.0, 4.0}};
  TMatrix<double> m3 = {{1.0, 2.0}, {3.0, 5.0}};  // Отличается один элемент
  TMatrix<double> m4 = {{1.0, 2.0}};              // Другое количество строк

  EXPECT_TRUE(m1 == m2);
  EXPECT_FALSE(m1 == m3);
  EXPECT_FALSE(m1 == m4);

  EXPECT_TRUE(m1 != m3);
  EXPECT_TRUE(m1 != m4);
}

TEST(TMatrixInherited, StreamOutputOperator) {
  TMatrix<int> m = {{1, 2}, {3, 4}};
  std::ostringstream oss;
  oss << m;

  std::string output = oss.str();
  EXPECT_TRUE(output.find("1") != std::string::npos);
  EXPECT_TRUE(output.find("2") != std::string::npos);
  EXPECT_TRUE(output.find("3") != std::string::npos);
  EXPECT_TRUE(output.find("4") != std::string::npos);
  EXPECT_TRUE(output.find("[") != std::string::npos);
}

TEST(TMatrixInherited, StreamInputOperator) {
  TMatrix<int> m;
  std::istringstream iss("2 2 10 20 30 40");
  // Расшифровка: 2 строки 2 столбца, { 10,20 }
  //                                  { 30,40 }

  iss >> m;

  EXPECT_EQ(m.getRows(), 2);
  EXPECT_EQ(m.getCols(), 2);
  EXPECT_EQ(m[0][0], 10);
  EXPECT_EQ(m[0][1], 20);
  EXPECT_EQ(m[1][0], 30);
  EXPECT_EQ(m[1][1], 40);
}

// Тесты не унаследованных методов

TEST(TMatrixOwn, MatrixMultiplication) {
  TMatrix<double> a = {{1.0, 2.0}, {3.0, 4.0}};  // почему capacity = 15?
  TMatrix<double> b = {{5.0, 6.0}, {7.0, 8.0}};

  // a * b = [[1*5+2*7, 1*6+2*8], [3*5+4*7, 3*6+4*8]] = [[19, 22], [43, 50]]
  TMatrix<double> result = a * b;
  EXPECT_DOUBLE_EQ(result(0, 0), 19.0);
  EXPECT_DOUBLE_EQ(result(0, 1), 22.0);
  EXPECT_DOUBLE_EQ(result(1, 0), 43.0);
  EXPECT_DOUBLE_EQ(result(1, 1), 50.0);
}

TEST(TMatrixOwn, MatrixMultiplicationNonSquare) {
  TMatrix<double> a = {{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};       // 2x3
  TMatrix<double> b = {{7.0, 8.0}, {9.0, 10.0}, {11.0, 12.0}};  // 3x2

  // Результат должен быть 2x2
  TMatrix<double> result = a * b;
  EXPECT_EQ(result.getRows(), 2);
  EXPECT_EQ(result.getCols(), 2);
  EXPECT_DOUBLE_EQ(result(0, 0), 58.0);   // 1*7+2*9+3*11
  EXPECT_DOUBLE_EQ(result(0, 1), 64.0);   // 1*8+2*10+3*12
  EXPECT_DOUBLE_EQ(result(1, 0), 139.0);  // 4*7+5*9+6*11
  EXPECT_DOUBLE_EQ(result(1, 1), 154.0);  // 4*8+5*10+6*12
}

TEST(TMatrixOwn, MatrixMultiplicationThrowsOnSizeMismatch) {
  TMatrix<double> a = {{1.0, 2.0}, {3.0, 4.0}};  // 2x2
  TMatrix<double> b = {{1.0, 2.0, 3.0}};         // 1x3

  EXPECT_THROW(a * b, std::logic_error);
}

TEST(TMatrixConstructorTest, BasicSquareMatrix) {
  const size_t rows = 2;
  const size_t cols = 2;
  int** data = new int*[rows];
  data[0] = new int[cols]{1, 2};
  data[1] = new int[cols]{3, 4};

  TMatrix<int> mat(rows, cols, data);

  EXPECT_EQ(mat.getRows(), 2);
  EXPECT_EQ(mat.getCols(), 2);

  EXPECT_EQ(mat(0, 0), 1);
  EXPECT_EQ(mat(0, 1), 2);
  EXPECT_EQ(mat(1, 0), 3);
  EXPECT_EQ(mat(1, 1), 4);

  delete[] data[0];
  delete[] data[1];
  delete[] data;
}

TEST(TMatrixConstructorTest, RectangularMatrixMoreRows) {
  const size_t rows = 3;
  const size_t cols = 2;
  double** data = new double*[rows];
  data[0] = new double[cols]{1.1, 2.2};
  data[1] = new double[cols]{3.3, 4.4};
  data[2] = new double[cols]{5.5, 6.6};

  TMatrix<double> mat(rows, cols, data);

  EXPECT_EQ(mat.getRows(), 3);
  EXPECT_EQ(mat.getCols(), 2);

  EXPECT_DOUBLE_EQ(mat(0, 0), 1.1);
  EXPECT_DOUBLE_EQ(mat(2, 1), 6.6);

  delete[] data[0];
  delete[] data[1];
  delete[] data[2];
  delete[] data;
}

TEST(TMatrixConstructorTest, RectangularMatrixMoreCols) {
  const size_t rows = 2;
  const size_t cols = 4;
  int** data = new int*[rows];
  data[0] = new int[cols]{1, 2, 3, 4};
  data[1] = new int[cols]{5, 6, 7, 8};

  TMatrix<int> mat(rows, cols, data);

  EXPECT_EQ(mat.getRows(), 2);
  EXPECT_EQ(mat.getCols(), 4);

  EXPECT_EQ(mat(0, 3), 4);
  EXPECT_EQ(mat(1, 0), 5);

  delete[] data[0];
  delete[] data[1];
  delete[] data;
}
TEST(TMatrixConstructorTest, EmptyMatrix) {
  // Передаем nullptr, так как циклы не должны выполниться
  TMatrix<int> mat0(0, 0, nullptr);
  EXPECT_EQ(mat0.getRows(), 0);
  EXPECT_EQ(mat0.getCols(), 0);

  // 0 строк, 5 столбцов
  TMatrix<int> mat1(0, 5, nullptr);
  EXPECT_EQ(mat1.getRows(), 0);
  EXPECT_EQ(mat1.getCols(), 0);
}
TEST(TMatrixTest, TransposeNonSquareMatrix) {
  // Создаем матрицу 2x3
  TMatrix<int> mat({{1, 2, 3}, {4, 5, 6}});

  mat.transpose();

  EXPECT_EQ(mat.getRows(), 3);
  EXPECT_EQ(mat.getCols(), 2);

  // Проверяем элементы
  EXPECT_EQ(mat(0, 0), 1);
  EXPECT_EQ(mat(0, 1), 4);

  EXPECT_EQ(mat(1, 0), 2);
  EXPECT_EQ(mat(1, 1), 5);

  EXPECT_EQ(mat(2, 0), 3);
  EXPECT_EQ(mat(2, 1), 6);
}
#endif