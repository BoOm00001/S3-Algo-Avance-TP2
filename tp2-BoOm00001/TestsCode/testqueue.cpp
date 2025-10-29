#include "stdafx.h"
#include "CppUnitTest.h"
#include "Queue.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TestsCode
{
  TEST_CLASS(TestsQueue)
  {
  public:

    TEST_METHOD(Contructor)
    {
      // PROF: Décommentez ce test et complétez les autres tests

    
      Queue queue;

      Assert::IsTrue(queue.isEmpty());
      Assert::AreEqual((unsigned int)0, queue.size());
    

    }

   
    // Test #2

    TEST_METHOD(ConstructorGetFirstNode_Default_FirstNodeNull)
    {
        Queue queue;

        Assert::IsTrue(queue.isEmpty());

        Assert::IsNull(queue.getFirstNode());
    }

    // Test #3
    TEST_METHOD(MultipleQueues_ShouldBeIndependentAndEmpty)
    {
        // Création de plusieurs files
        Queue queue1;
        Queue queue2;
        Queue queue3;

        // Vérification que chacune est vide après construction
        Assert::IsTrue(queue1.isEmpty());
        Assert::IsTrue(queue2.isEmpty());
        Assert::IsTrue(queue3.isEmpty());

        // Ajouter un élément dans queue1
        Block b1(5,5,'D');
        queue1.push_back(b1);

        // Vérifier que queue2 et queue3 restent vides
        Assert::IsTrue(queue2.isEmpty());
        Assert::IsTrue(queue3.isEmpty());

        // Vérifier que queue1 n'est plus vide
        Assert::IsFalse(queue1.isEmpty());
    }

    // Test 4
    TEST_METHOD(Queue_ShouldStoreBlocks)
    {
        Queue queue;
        Block b1(1, 2, 'A'); // Création d’un Block
        queue.push_back(b1);

        // Vérifie que le premier nœud n'est pas nullptr
        const Node* firstNode = queue.getFirstNode();
        Assert::IsNotNull(firstNode);

        // Vérifie que le contenu du premier nœud est exactement le Block ajouté
        const Block& content = firstNode->getContent();
        Assert::IsTrue(content == b1);
    }


    // Test #5
    TEST_METHOD(Queue_DynamicAllocationAndDeletion_NoMemoryLeak)
    {
        // Alloue dynamiquement une Queue
        Queue* queue = new Queue();

        // Vérifie qu'elle est bien vide après construction
        Assert::IsTrue(queue->isEmpty());

        // Supprime immédiatement la Queue
        delete queue;

        // Si aucune exception n’est levée et que le programme ne plante pas, le test passe.
        // Les outils de détection de fuite mémoire externes (Valgrind, Visual Studio Diagnostics) peuvent être utilisés pour confirmer qu’il n’y a pas de fuite.
    }

    // Test #6
    TEST_METHOD(MultipleQueues_Creation_NoCrash)
    {
        const int NUM_QUEUES = 100;
        for (int i = 0; i < NUM_QUEUES; i++)
        {
            Queue q;  // Création automatique sur la pile
            Assert::IsTrue(q.isEmpty()); // Chaque queue doit commencer vide
        }
        // À la fin de la boucle, toutes les queues ont été détruites automatiquement
        // Si le destructeur est correct, pas de fuite mémoire ni crash
    }

    // Test #7
    TEST_METHOD(DestroyQueueWithOneBlock_NoLeak)
    {
        Queue* q = new Queue();                  // Création dynamique
        Block b(0, 0, 'A');                      // Un seul block
        q->push_back(b);                         // On l’ajoute à la queue

        Assert::IsFalse(q->isEmpty());           // Vérifie que la queue n’est plus vide
        Assert::AreEqual(1u, q->size());         // Vérifie qu’il y a bien 1 élément

        delete q;                                // Destruction immédiate
        // Si le destructeur est correct, le nœud alloué est libéré sans fuite mémoire ni crash
    }

    // Test #8
    TEST_METHOD(DestroyQueueWithMultipleBlocks_NoLeak)
    {
        // Arrange
        Queue* queue = new Queue();

        // Act : on ajoute plusieurs Blocks
        queue->push_back(Block(3,3,'E'));
        queue->push_back(Block(3,3,'D'));
        queue->push_back(Block(3,3,'F'));

        // Assert : avant suppression, il doit y avoir 3 éléments
        Assert::AreEqual((size_t)3, queue->size());

        // Act : on détruit la queue -> destructeur doit libérer tous les nœuds
        delete queue;

       // Pas besoin d'assert 
    }

    // Test #9
    TEST_METHOD(DestroyLargeQueue_NoLeak)
    {
        // Création d'une queue volumineuse
        Queue* q = new Queue();

        // Ajout de 200 Blocks
        for (int i = 0; i < 200; ++i)
        {
            q->push_back(Block(i, i, 'A' + (i % 26))); // Valeurs cycliques A-Z
        }

        // Vérification que la queue contient bien 200 éléments
        Assert::AreEqual((size_t)200, q->size(), L"La queue devrait contenir 200 éléments");

        // Destruction de la queue
        delete q;

        // Aucun Assert possible après delete, mais le test passera si :
        // - Aucun crash ne survient
        // - Pas de fuite mémoire (à vérifier avec Valgrind ou Visual Studio Diagnostic Tools)
    }

    // Test #10
    TEST_METHOD(PushBack_TwoBlocks_OrderCorrect)
    {
        Queue q;

        // Ajout du premier Block
        Block b1(0, 0, 'A');
        q.push_back(b1);

        // Ajout du deuxième Block
        Block b2(1, 1, 'B');
        q.push_back(b2);

        // Vérification de la taille
        Assert::AreEqual((size_t)2, q.size(), L"La queue devrait contenir 2 éléments");

        // Vérification que firstNode contient le premier Block ajouté
        const Node* first = q.getFirstNode();
        Assert::IsNotNull(first, L"firstNode ne doit pas être nullptr");
        Assert::AreEqual('A', first->getContent().value, L"firstNode doit contenir le premier Block ajouté");

        // Vérification que lastNode contient le deuxième Block ajouté
        const Node* last = q.getLastNode();
        Assert::IsNotNull(last, L"lastNode ne doit pas être nullptr");
        Assert::AreEqual('B', last->getContent().value, L"lastNode doit contenir le dernier Block ajouté");

        // Vérification que firstNode et lastNode sont bien différents
        Assert::IsTrue(first != last, L"firstNode et lastNode doivent pointer vers des nœuds différents");
    }

    // Test #11
    TEST_METHOD(PushBack_LargeNumberOfBlocks_QueueHandlesAll)
    {
        Queue q;
        const int numBlocks = 200;

        // Ajout de 200 Blocks
        for (int i = 0; i < numBlocks; ++i)
        {
            q.push_back(Block(i, i, 'A' + (i % 26))); // Valeurs cycliques de 'A' à 'Z'
        }

        // Vérifier que la taille est correcte
        Assert::AreEqual((size_t)numBlocks, q.size(), L"La queue devrait contenir 200 éléments");

        // Vérifier les valeurs et l'ordre
        const Node* current = q.getFirstNode();
        for (int i = 0; i < numBlocks; ++i)
        {
            Block expectedBlock(i, i, 'A' + (i % 26));
            Assert::IsNotNull(current, L"Le nœud ne devrait pas être nullptr");
            Assert::IsTrue(current->getContent() == expectedBlock, L"Le Block ne correspond pas à l'attendu");
            current = current->getNext();
        }

        // Vérifier qu’il n’y a plus de nœud après le dernier
        Assert::IsNull(current, L"Aucun nœud ne devrait suivre le dernier Block");
    }
   
    // Test #12
    TEST_METHOD(PopFront_MultipleBlocks_FirstInsertedRemoved)
    {
        Queue q;

        // Ajout de plusieurs Blocks
        q.push_back(Block(0, 0, 'A'));
        q.push_back(Block(1, 1, 'B'));
        q.push_back(Block(2, 2, 'C'));

        // Vérifier la taille initiale
        Assert::AreEqual((size_t)3, q.size(), L"La queue devrait contenir 3 éléments");

        // Vérifier que le premier élément est correct avant de le retirer
        const Node* firstNode = q.getFirstNode();
        Assert::AreEqual(0, firstNode->getContent().row, L"Ligne du Block en tête incorrecte");
        Assert::AreEqual(0, firstNode->getContent().col, L"Colonne du Block en tête incorrecte");
        Assert::AreEqual('A', firstNode->getContent().value, L"Valeur du Block en tête incorrecte");

        // Retirer le premier élément
        q.pop_front();

        // Vérifier que la taille a décru
        Assert::AreEqual((size_t)2, q.size(), L"La queue devrait maintenant contenir 2 éléments");

        // Vérifier que le nouveau premier élément est le second ajouté
        firstNode = q.getFirstNode();
        Assert::AreEqual(1, firstNode->getContent().row, L"Ligne du nouveau premier Block incorrecte");
        Assert::AreEqual(1, firstNode->getContent().col, L"Colonne du nouveau premier Block incorrecte");
        Assert::AreEqual('B', firstNode->getContent().value, L"Valeur du nouveau premier Block incorrecte");
    }

    // Test #13
    TEST_METHOD(PopFront_UntilEmpty_QueueIsEmpty)
    {
        Queue q;

        // Ajouter plusieurs Blocks
        const int numBlocks = 5;
        for (int i = 0; i < numBlocks; ++i)
        {
            q.push_back(Block(i, i, 'A' + i));
        }

        // Retirer tous les éléments un par un
        for (int i = 0; i < numBlocks; ++i)
        {
            Assert::IsFalse(q.isEmpty(), L"La queue ne devrait pas être vide avant d'avoir tout retiré");
            q.pop_front(); // pop_front retourne void
        }

        // Après avoir retiré tous les éléments, la queue doit être vide
        Assert::IsTrue(q.isEmpty(), L"La queue devrait être vide après avoir retiré tous les éléments");
        Assert::IsNull(q.getFirstNode(), L"Le premier Node doit être nullptr après vidage complet");
    }

    // Test #14
    TEST_METHOD(PopFront_OnEmptyQueue_ThrowsException)
    {
        Queue q; // file vide

        // Vérifie que pop_front lève bien une exception
        auto func = [&]() { q.pop_front(); };
        Assert::ExpectException<std::runtime_error>(func, L"pop_front() sur une file vide doit lever std::runtime_error");
    }

    // Test #15
    TEST_METHOD(Front_WithIdenticalBlocks_ReturnsFirstInserted)
    {
        Queue q;

        // On crée 3 Blocks identiques
        Block b1(0, 0, 'X');
        Block b2(0, 0, 'X');
        Block b3(0, 0, 'X');

        // On les ajoute dans la queue
        q.push_back(b1);
        q.push_back(b2);
        q.push_back(b3);

        // Vérifie que front() retourne le premier Block ajouté
        const Block& first = q.front();
        Assert::IsTrue(first == b1, L"front() devrait retourner le premier Block ajouté");
    }

    // Test #16
    TEST_METHOD(GetLastNode_EmptyQueue_ReturnsNullptr)
    {
        Queue q;
        const Node* last = q.getLastNode();
        Assert::IsNull(last, L"La queue vide doit retourner nullptr pour getLastNode()");
    }

    // Test #17
    TEST_METHOD(GetLastNode_OneBlock_FirstEqualsLast)
    {
        Queue q;
        Block b(0, 0, 'A');
        q.push_back(b);

        const Node* first = q.getFirstNode();
        const Node* last = q.getLastNode();

        Assert::IsNotNull(first, L"Le premier nœud ne doit pas être nullptr");
        Assert::IsNotNull(last, L"Le dernier nœud ne doit pas être nullptr");
        Assert::IsTrue(first == last, L"Le premier et le dernier nœud doivent être identiques");
    }

    // Test #18
    TEST_METHOD(Front_WithElements_ReturnsFirstBlock)
    {
        Queue q;
        Block b1(0, 0, 'A');
        Block b2(1, 1, 'B');
        q.push_back(b1);
        q.push_back(b2);

        const Block& first = q.front();
        Assert::IsTrue(first == b1, L"front() doit retourner le premier Block ajouté");
    }

    // Test #19
    TEST_METHOD(Front_AfterPopFront_UpdatesCorrectly)
    {
        Queue q;
        Block b1(0, 0, 'A');
        Block b2(1, 1, 'B');
        q.push_back(b1);
        q.push_back(b2);

        q.pop_front(); // Retire b1

        const Block& first = q.front();
        Assert::AreEqual(b2.row, first.row);
        Assert::AreEqual(b2.col, first.col);
        Assert::AreEqual(b2.value, first.value);
    }

    // Test #20
    TEST_METHOD(Front_AfterClear_Throws)
    {
        Queue q;
        q.push_back(Block(0, 0, 'A'));
        q.push_back(Block(1, 1, 'B'));

        q.clear();
        auto func = [&]() { q.front(); };
        Assert::ExpectException<std::runtime_error>(func);
    }

    // Test #21
    TEST_METHOD(OperatorEqual_BothEmpty_ReturnsTrue)
    {
        Queue q1;
        Queue q2;
        Assert::IsTrue(q1 == q2);
    }

    // Test #22
    TEST_METHOD(OperatorEqual_OneEmptyOneNonEmpty_ReturnsFalse)
    {
        Queue q1;
        Queue q2;
        q2.push_back(Block(0, 0, 'A'));
        Assert::IsFalse(q1 == q2);
    }

    // Test #23
    TEST_METHOD(OperatorEqual_SingleBlockIdentical_ReturnsTrue)
    {
        Queue q1;
        Queue q2;
        Block b(0, 0, 'A');
        q1.push_back(b);
        q2.push_back(b);
        Assert::IsTrue(q1 == q2);
    }

    // Test #24
    TEST_METHOD(OperatorEqual_MultipleBlocksIdenticalOrder_ReturnsTrue)
    {
        Queue q1;
        Queue q2;

        for (int i = 0; i < 5; ++i)
        {
            Block b(i, i, 'A' + i);
            q1.push_back(b);
            q2.push_back(b);
        }

        Assert::IsTrue(q1 == q2);
    }

    // Test #25
    TEST_METHOD(OperatorEqual_SameBlocksDifferentOrder_ReturnsFalse)
    {
        Queue q1;
        Queue q2;

        Block b1(0, 0, 'A');
        Block b2(1, 1, 'B');

        q1.push_back(b1);
        q1.push_back(b2);

        q2.push_back(b2);
        q2.push_back(b1);

        Assert::IsFalse(q1 == q2);
    }


  };
}


