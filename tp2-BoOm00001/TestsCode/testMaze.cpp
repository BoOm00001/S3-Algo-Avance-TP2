#include "stdafx.h"
#include "CppUnitTest.h"
#include "Maze.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define I  std::numeric_limits<int>::max()

namespace TestsCode
{
  TEST_CLASS(MazeTests)
  {
   
  public:

    TEST_METHOD(Constructor_ValidSize_WidthAndHeightOK)
    {
      Maze maze;

      Assert::AreEqual(-1, maze.getWidth());
      Assert::AreEqual(-1, maze.getHeight());
    }
    TEST_METHOD(parseFromMemory_Valid5x5Grid_LoadingOK)
    {
      Maze maze;
      std::string stringData = 
R"(5 5 **F**
*   *
*   *
*   *
*D***)";
      maze.parseFromMemory(stringData);

      Assert::AreEqual(5, maze.getWidth());
      Assert::AreEqual(5, maze.getHeight());
      Assert::IsTrue(maze.isValid()); 

      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 5; j++)
        {
          Assert::AreEqual(stringData[4+ i * 5 + j + i], maze.getAt(i, j)); // Assuming getMaze() returns the maze array
        }
      }
    }
    TEST_METHOD(computeCosts_Valid5x5Grid_CostsOK)
    {      
      Maze maze;
      std::string stringData =
        R"(5 5 **F**
*   *
*   *
*   *
*D***)";
      int EXPECTED_DISPLACEMENTS[5][5] = {
      {-1,-1,5,-1,-1},
      {-1,3,4,5,-1},
      {-1,2,3,4,-1},
      {-1,1,2,3,-1},
      {-1,0,-1,-1,-1}
      };
        
      maze.parseFromMemory(stringData);

      maze.computeNumberOfDisplacements();
      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 5; j++)
        {
          Assert::AreEqual(EXPECTED_DISPLACEMENTS[i][j], maze.getNumberOfDisplacementToReachCoordinates(i,j)); // Assuming getMaze() returns the maze array
        }
      }
    }
    TEST_METHOD(computeCosts_Valid5x5GridWithSomeUnreachableCells_CostsOK)
    {      
      Maze maze;
      std::string stringData =
        R"(5 5 **F**
*   *
*****
*   *
*D***)";
      int EXPECTED_DISPLACEMENTS[5][5] = {
      {-1,-1,-1,-1,-1},
      {-1,-1,-1,-1,-1},
      {-1,-1,-1,-1,-1},
      {-1,1,2,3,-1},
      {-1,0,-1,-1,-1}
      };

      maze.parseFromMemory(stringData);

      maze.computeNumberOfDisplacements();
      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 5; j++)
        {
          Assert::AreEqual(EXPECTED_DISPLACEMENTS[i][j], maze.getNumberOfDisplacementToReachCoordinates(i, j)); // Assuming getMaze() returns the maze array
        }
      }
    }
  };
}