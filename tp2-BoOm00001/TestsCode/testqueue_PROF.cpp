#include "stdafx.h"
#include "CppUnitTest.h"
#include "Queue.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace TestsCode
{
  TEST_CLASS(TestsQueue_PROF)
  {
  public:

    TEST_METHOD(q_01_Queue__IsEmptySizeEqualsZero)
    {
      // Arrange / act
      Queue queue;

      // Assert
      Assert::AreEqual((unsigned int)0, queue.size());
      Assert::IsTrue(queue.isEmpty());
      Assert::IsNull(queue.firstNode);
    }

    TEST_METHOD(q_02_push_back__NotEmptySize1)
    {
      // Arrange 
      Queue queue;
      Block aBlock;

      // Act
      queue.push_back(aBlock);

      // Assert
      Assert::AreEqual((unsigned int)1, queue.size());
      Assert::IsFalse(queue.isEmpty());
      Assert::IsNotNull(queue.firstNode);
      Assert::IsTrue(aBlock== queue.firstNode->getContent());
    }
    TEST_METHOD(q_03_push_back_NotEmptyQueue_NotEmptySize2)
    {
      // Arrange 
      Queue queue;
      Block aBlock1, aBlock2;
      queue.push_back(aBlock1);

      // Act
      queue.push_back(aBlock2);

      // Assert
      Assert::AreEqual((unsigned int)2, queue.size());
      Assert::IsFalse(queue.isEmpty());
      Assert::IsNotNull(queue.firstNode);
      Assert::IsTrue(aBlock1 == queue.firstNode->getContent());
      Assert::IsTrue(aBlock2 == queue.firstNode->getNext()->getContent());
    }

    TEST_METHOD(q_04_push_back_ManyItemsAdded_NotEmptySizeMany)
    {
      // Arrange 
      const int NUM_BLOCKS = 10;
      Queue queue;
      Block blocks[NUM_BLOCKS];
      
      // Act
      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        queue.push_back(blocks[i]);
      }
      

      // Assert
      Assert::AreEqual((unsigned int)NUM_BLOCKS, queue.size());
      Node* current = queue.firstNode;
      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        Assert::IsTrue(blocks[i] == current->getContent());
        current= current->getNext();
      }
      
      
    }
    TEST_METHOD(q_05_pop_front_QueueWithSize1_EmptySize0)
    {
      // Arrange 
      Queue queue;
      Block aBlock;
      queue.push_back(aBlock);

      // Act
      queue.pop_front();

      // Assert
      Assert::AreEqual((unsigned int)0, queue.size());
      Assert::IsTrue(queue.isEmpty());
      Assert::IsNull(queue.firstNode);
    }
    TEST_METHOD(q_06_pop_front_ManyItems_NotEmptySizeManyMinusOne)
    {
      // Arrange 
      const int NUM_BLOCKS = 10;
      Queue queue;
      Block firstBlock;
      Block blocks[NUM_BLOCKS];
      queue.push_back(firstBlock);

      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        queue.push_back(blocks[i]);
      }

      // Act
      queue.pop_front();

      // Assert
      Assert::AreEqual((unsigned int)NUM_BLOCKS, queue.size());
      Node* current = queue.firstNode;
      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        Assert::IsTrue(blocks[i] == current->getContent());
        current = current->getNext();
      }


    }
    TEST_METHOD(q_07_pop_front_EmptyQueue_Runtime_error)
    {
      // Arrange
      bool testPassed = false;
      Queue queue;
      try
      {
        queue.pop_front();
      }
      catch (const std::runtime_error& e)
      {
        testPassed = true;
      }
      Assert::IsTrue(testPassed);
       
    }
    TEST_METHOD(q_08_destructor_NotEmptyQueue_EmptySize0)
    {
      // Arrange 
      const int NUM_BLOCKS = 10;
      Queue queue;
      Block blocks[NUM_BLOCKS];

      // Act
      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        queue.push_back(blocks[i]);
      }

      // Act
      // On ne fait jamais cela normalement!
      queue.~Queue();

      // Assert
      Assert::AreEqual((unsigned int)0, queue.size());
      Assert::IsTrue(queue.isEmpty());
      Assert::IsNull(queue.firstNode);
    }
    TEST_METHOD(q_09_front_EmptyQueue_Runtime_error)
    {
      // Arrange
      bool testPassed = false;
      Queue queue;
      try
      {
        queue.front();
      }
      catch (const std::runtime_error& e)
      {
        testPassed = true;
      }
      Assert::IsTrue(testPassed);
    }
    TEST_METHOD(q_10_front_NotEmptyQueue_GoodElement)
    {
      // Arrange 
      const int NUM_BLOCKS = 10;
      Queue queue;
      Block blocks[NUM_BLOCKS];

      // Act
      for (int i = 0; i < NUM_BLOCKS; i++)
      {
        queue.push_back(blocks[i]);
      }

      // Act
      const Block& frontBlock = queue.front();

      // Assert
      Assert::IsTrue(blocks[0]==frontBlock);
    }
  };
}