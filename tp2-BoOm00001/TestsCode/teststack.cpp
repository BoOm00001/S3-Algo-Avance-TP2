#include "stdafx.h"
#include "CppUnitTest.h"
#include "Stack.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TestsCode
{
    TEST_CLASS(TestsStack){
        public :

            TEST_METHOD(Constructor){

                // TODO: Ici, votre code de test
                Stack stack;

    Assert::IsTrue(stack.isEmpty());
    Assert::AreEqual((unsigned int)0, stack.size());

}

// Test #1
TEST_METHOD(CopyConstructor_CopiesAllNodes)
{
    Stack original;
    original.push(Block(0, 0, 'A'));
    original.push(Block(1, 1, 'B'));
    original.push(Block(2, 2, 'C'));

    // Utiliser le constructeur de copie
    Stack copy(original);

    // Vérifier que la copie a les mêmes éléments dans le bon ordre
    Assert::AreEqual((size_t)3, copy.size());
    const Node *first = copy.getFirstNode();
    Assert::AreEqual('C', first->getContent().value);
    first = first->getNext();
    Assert::AreEqual('B', first->getContent().value);
    first = first->getNext();
    Assert::AreEqual('A', first->getContent().value);
    Assert::IsNull(first->getNext());

    // Vérifier que l'original est intact
    Assert::AreEqual((size_t)3, original.size());
    first = original.getFirstNode();
    Assert::AreEqual('C', first->getContent().value);
    first = first->getNext();
    Assert::AreEqual('B', first->getContent().value);
    first = first->getNext();
    Assert::AreEqual('A', first->getContent().value);
    Assert::IsNull(first->getNext());
}

// Test #2
TEST_METHOD(CopyConstructor_IndependentCopy_OrderMaintained)
{
    Stack original;
    // Empiler plusieurs Blocks
    original.push(Block(0, 0, 'A'));
    original.push(Block(1, 1, 'B'));
    original.push(Block(2, 2, 'C')); // dernier ajouté = firstNode

    // Utiliser le constructeur de copie
    Stack copie(original);

    // Vérifier que la copie contient les mêmes éléments dans le bon ordre
    const Node *currentOrig = original.getFirstNode();
    const Node *currentCopy = copie.getFirstNode();

    while (currentOrig != nullptr && currentCopy != nullptr)
    {
        // prof
        // Tu devais juste faire un AreEqual
        Assert::AreEqual(currentOrig->getContent().row, currentCopy->getContent().row);
        Assert::AreEqual(currentOrig->getContent().col, currentCopy->getContent().col);
        Assert::AreEqual(currentOrig->getContent().value, currentCopy->getContent().value);

        // Vérifier que les nœuds sont distincts (pas les mêmes adresses)
        Assert::IsTrue(currentOrig != currentCopy);

        currentOrig = currentOrig->getNext();
        currentCopy = currentCopy->getNext();
    }

    // Les deux piles doivent avoir fini en même temps
    Assert::IsNull(currentOrig);
    Assert::IsNull(currentCopy);

    // Modifier la copie et vérifier que l’original n’est pas affecté
    copie.pop();
    Assert::AreEqual((size_t)3, original.size());
    Assert::AreEqual((size_t)2, copie.size());
}

// Test #3
TEST_METHOD(Stack_DefaultConstructor_Empty)
{
    Stack s; // Création d'une pile avec le constructeur par défaut

    Assert::IsNull(s.getFirstNode());
    Assert::IsTrue(s.isEmpty());
}

// Test #4
TEST_METHOD(Stack_MultipleStacks_Independent)
{
    Stack s1;
    Stack s2;
    Stack s3;

    // Empiler un élément seulement dans s1
    s1.push(Block(0, 0, 'A'));

    // Vérifications
    Assert::IsFalse(s1.isEmpty()); // s1 contient un élément
    Assert::IsTrue(s2.isEmpty());  // s2 reste vide
    Assert::IsTrue(s3.isEmpty());  // s3 reste vide
}

// Test #5
TEST_METHOD(Stack_TypeStoredCorrectly)
{
    Stack s;
    Block b(0, 0, 'A');
    s.push(b);

    const Node *n = s.getFirstNode();
    Assert::IsNotNull(n);
    Assert::IsTrue(n->getContent() == b);
}

// Test #6
TEST_METHOD(Stack_DynamicAllocation_NoLeak)
{
    Stack *s = new Stack();
    // prof
    // Tu ne fais aucune assertion. Ça ne peut pas échouer... Ce n'est pas un test valide
    delete s; // Le destructeur doit libérer correctement la mémoire
}

// Test #7
TEST_METHOD(Stack_AutomaticScope_DestructorCalled)
{
    {
        Stack s;
        s.push(Block(0, 0, 'A'));
        s.push(Block(1, 1, 'B'));
        s.push(Block(2, 2, 'C'));
        // À la sortie de cette portée, le destructeur doit être appelé automatiquement
    }
    // prof
    // Tu ne fais aucune assertion. Ça ne peut pas échouer... Ce n'est pas un test valide
    // Ici, le destructeur a déjà été appelé, aucune fuite ni crash ne doit survenir
}

// Test #8
TEST_METHOD(Constructor_MultipleInstances_Performance)
{
    const int numStacks = 1000;
    for (int i = 0; i < numStacks; ++i)
    {
        Stack s;
        s.push(Block(i, i, 'A' + (i % 26)));
        s.push(Block(i + 1, i + 1, 'B' + (i % 26)));
        // Destruction implicite à la fin de la portée
    }
}

// Test #9
TEST_METHOD(MultipleStacks_IndependentDestruction_NoInterference)
{
    // Création de deux piles distinctes
    Stack s1;
    Stack s2;

    // Remplir s1 avec 3 Blocks
    s1.push(Block(0, 0, 'A'));
    s1.push(Block(1, 1, 'B'));
    s1.push(Block(2, 2, 'C'));

    // Remplir s2 avec 2 Blocks différents
    s2.push(Block(10, 10, 'X'));
    s2.push(Block(20, 20, 'Y'));

    // Vérifier les tailles avant destruction
    Assert::AreEqual((size_t)3, s1.size());
    Assert::AreEqual((size_t)2, s2.size());

    // Détruire une pile temporaire basée sur s1
    {
        Stack temp = s1; // temp sera détruit à la fin de ce scope
    }

    // Vérifier que s2 n'a pas été affectée
    Assert::AreEqual((size_t)2, s2.size());

    // Vérifier le contenu de s2
    const Node *current = s2.getFirstNode();
    Assert::IsNotNull(current);
    Assert::AreEqual(20, current->getContent().row); // LIFO : dernier ajouté est en firstNode
    current = current->getNext();
    Assert::IsNotNull(current);
    Assert::AreEqual(10, current->getContent().row);
    Assert::IsNull(current->getNext()); // Il n'y a que deux éléments
}

// Test #10
TEST_METHOD(DestroyLargeStack_NoCrashOrLeak)
{
    Stack s;

    // Empiler 200 Blocks
    for (int i = 0; i < 200; ++i)
    {
        s.push(Block(i, i, 'A' + (i % 26)));
    }

    // Vérifier la taille avant destruction
    Assert::AreEqual((size_t)200, s.size());

    // Le destructeur sera appelé automatiquement à la fin du scope
    // Le test passe si aucune exception ou crash n'arrive
}

// Test #11
TEST_METHOD(Push_SingleBlock_FirstNodeUpdated)
{
    Stack s;
    Block b(0, 0, 'A');

    s.push(b);

    const Node *first = s.getFirstNode();
    Assert::IsNotNull(first);
    Assert::AreEqual(b.row, first->getContent().row);
    Assert::AreEqual(b.col, first->getContent().col);
    Assert::AreEqual(b.value, first->getContent().value);
}

// Test #12
TEST_METHOD(Push_MultipleBlocks_OrderIsCorrect)
{
    Stack s;

    // Empiler plusieurs Blocks
    s.push(Block(0, 0, 'A'));
    s.push(Block(1, 1, 'B'));
    s.push(Block(2, 2, 'C'));

    // Vérifier que le premier noeud est le dernier empilé
    const Node *current = s.getFirstNode();
    Assert::AreEqual(2, current->getContent().row);
    Assert::AreEqual(2, current->getContent().col);
    Assert::AreEqual('C', current->getContent().value);

    // Vérifier le deuxième noeud
    current = current->getNext();
    Assert::AreEqual(1, current->getContent().row);
    Assert::AreEqual(1, current->getContent().col);
    Assert::AreEqual('B', current->getContent().value);

    // Vérifier le troisième noeud
    current = current->getNext();
    Assert::AreEqual(0, current->getContent().row);
    Assert::AreEqual(0, current->getContent().col);
    Assert::AreEqual('A', current->getContent().value);

    // Vérifier qu'il n'y a pas d'autres noeuds
    current = current->getNext();
    Assert::IsNull(current);
}

// Test #13
TEST_METHOD(Push_TwoIdenticalBlocks_NodesDistinct)
{
    Stack s;

    Block b1(0, 0, 'A');
    Block b2(0, 0, 'A'); // même contenu que b1

    s.push(b1);
    s.push(b2);

    const Node *first = s.getFirstNode();
    const Node *second = first->getNext();

    // Vérifier que les contenus sont corrects
    Assert::IsTrue(first->getContent() == b2);
    Assert::IsTrue(second->getContent() == b1);

    // Vérifier que les nœuds sont distincts en mémoire
    Assert::IsTrue(first != second);
}

// Test #14
TEST_METHOD(Push_LargeNumberOfBlocks_StackHandlesAll)
{
    Stack s;
    const int numBlocks = 200;

    // Empiler 200 Blocks
    for (int i = 0; i < numBlocks; ++i)
    {
        s.push(Block(i, i, 'A' + (i % 26)));
    }

    // Vérifier que la taille est correcte
    Assert::AreEqual((size_t)numBlocks, s.size());

    // Vérifier que le dernier ajouté est en getFirstNode()
    const Node *first = s.getFirstNode();
    Assert::IsNotNull(first);
    Assert::AreEqual(numBlocks - 1, first->getContent().row);
    Assert::AreEqual(numBlocks - 1, first->getContent().col);
    Assert::IsTrue(first->getContent().value == 'A' + ((numBlocks - 1) % 26));
}

// Test #15
TEST_METHOD(Pop_SingleBlock_StackBecomesEmpty)
{
    Stack s;
    Block b(0, 0, 'A');

    s.push(b);

    // La pile n'est pas vide après l'ajout
    Assert::IsFalse(s.isEmpty());

    // Retirer l'élément
    s.pop();

    // Vérifier que la pile est maintenant vide
    Assert::IsTrue(s.isEmpty());
}

// Test #16
TEST_METHOD(Pop_MultipleBlocks_LastInsertedRemoved)
{
    Stack s;

    // Empiler plusieurs Blocks
    Block b1(0, 0, 'A');
    Block b2(1, 1, 'B');
    Block b3(2, 2, 'C');

    s.push(b1);
    s.push(b2);
    s.push(b3);

    // Retirer le dernier élément
    s.pop();

    // Vérifier que la taille est maintenant 2
    Assert::AreEqual((size_t)2, s.size());

    // Vérifier que le nouveau firstNode est b2 (dernier ajouté avant b3)
    const Node *first = s.getFirstNode();
    Assert::AreEqual(b2.value, first->getContent().value);
    Assert::AreEqual(b2.row, first->getContent().row);
    Assert::AreEqual(b2.col, first->getContent().col);
}

// Test #17
TEST_METHOD(Pop_AllElements_PileBecomesEmpty)
{
    Stack s;

    // Empiler plusieurs Blocks
    Block b1(0, 0, 'A');
    Block b2(1, 1, 'B');
    Block b3(2, 2, 'C');

    s.push(b1);
    s.push(b2);
    s.push(b3);

    // Vider la pile
    s.pop();
    s.pop();
    s.pop();

    // Vérifier que la pile est vide
    Assert::IsTrue(s.isEmpty());
    Assert::IsNull(s.getFirstNode());
}

// Test #18
TEST_METHOD(Pop_EmptyStack_ThrowsException)
{
    Stack s;

    auto func = [&]()
    { s.pop(); };

    Assert::ExpectException<std::runtime_error>(func);
}

// Test #19
TEST_METHOD(Pop_SingleElement_FirstNodeBecomesNull)
{
    Stack s;
    Block b(0, 0, 'A');
    s.push(b);

    s.pop();

    Assert::IsTrue(s.isEmpty());
    Assert::IsNull(s.getFirstNode());
}

// Test #20
TEST_METHOD(MixedPushPop_OrderIntegrity)
{
    Stack s;
    Block b1(0, 0, 'A');
    Block b2(1, 1, 'B');
    Block b3(2, 2, 'C');
    Block b4(3, 3, 'D');

    s.push(b1);
    s.push(b2);
    s.push(b3);

    s.pop();    // retire b3
    s.push(b4); // ajoute b4

    // Vérification de l'ordre actuel (dernier ajouté en firstNode)
    const Node *current = s.getFirstNode();
    Assert::AreEqual(b4.value, current->getContent().value);
    current = current->getNext();
    Assert::AreEqual(b2.value, current->getContent().value);
    current = current->getNext();
    Assert::AreEqual(b1.value, current->getContent().value);
}

// Test #21
TEST_METHOD(Top_EmptyStack_Throws)
{
    Stack s;
    auto func = [&]()
    { s.top(); };
    Assert::ExpectException<std::runtime_error>(func);
}

// Test #22
TEST_METHOD(Top_SingleBlock_ReturnsSameAndUnchanged)
{
    Stack s;
    Block b(0, 0, 'A');

    s.push(b);

    // Appeler top()
    Block topBlock = s.top();

    // Vérifier que le Block retourné est identique à celui empilé
    Assert::AreEqual(b.row, topBlock.row);
    Assert::AreEqual(b.col, topBlock.col);
    Assert::AreEqual(b.value, topBlock.value);

    // Vérifier que la pile n’a pas été modifiée
    Assert::IsFalse(s.isEmpty());
    Assert::AreEqual((size_t)1, s.size());

    // Vérifier que le firstNode pointe toujours sur le même Block
    const Node *first = s.getFirstNode();
    Assert::AreEqual(b.row, first->getContent().row);
    Assert::AreEqual(b.col, first->getContent().col);
    Assert::AreEqual(b.value, first->getContent().value);
}

// Test #24
TEST_METHOD(Top_MultipleBlocks_LastInsertedReturned)
{
    Stack s;
    Block b1(0, 0, 'A');
    Block b2(1, 1, 'B');
    Block b3(2, 2, 'C');

    s.push(b1);
    s.push(b2);
    s.push(b3);

    // top() doit retourner le dernier Block ajouté (b3)
    const Block &topBlock = s.top();
    Assert::AreEqual(b3.row, topBlock.row);
    Assert::AreEqual(b3.col, topBlock.col);
    Assert::AreEqual(b3.value, topBlock.value);

    // Vérifier que les nœuds restent correctement chaînés
    const Node *first = s.getFirstNode();
    Assert::IsNotNull(first);
    Assert::AreEqual(b3.value, first->getContent().value);
    Assert::IsNotNull(first->getNext());
    Assert::AreEqual(b2.value, first->getNext()->getContent().value);
    Assert::IsNotNull(first->getNext()->getNext());
    Assert::AreEqual(b1.value, first->getNext()->getNext()->getContent().value);
    Assert::IsNull(first->getNext()->getNext()->getNext());
}

// Test #25
TEST_METHOD(Clear_NonEmptyStack)
{
    Stack s;
    s.push(Block(0, 0, 'A'));
    s.push(Block(1, 1, 'B'));
    s.push(Block(2, 2, 'C'));

    s.clear();

    Assert::IsTrue(s.isEmpty());
    Assert::AreEqual((size_t)0, s.size());

    // Vérifier que top() lève une exception après clear
    auto func = [&]()
    { s.top(); };
    Assert::ExpectException<std::runtime_error>(func);
}

// Test #26
TEST_METHOD(Clear_EmptyStack)
{
    Stack s;   // pile déjà vide
    s.clear(); // ne doit rien casser

    Assert::IsTrue(s.isEmpty());
    Assert::AreEqual((size_t)0, s.size());
}

// Test #27
TEST_METHOD(Operator_SelfAssignment)
{
    Stack s;
    s.push(Block(0, 0, 'A'));
    s.push(Block(1, 1, 'B'));

    s = s; // auto-assignation

    Assert::AreEqual((size_t)2, s.size());
    const Node *first = s.getFirstNode();
    Assert::AreEqual('B', first->getContent().value);
    first = first->getNext();
    Assert::AreEqual('A', first->getContent().value);
}

// Compl�tez les tests ici
// Exemples de tests � produire:
// Tester un push sur pile vide (v�rifiez la taille, si la pile est vide, le contenu du top)
//  ...

// Plus difficile car syntaxe diff�rente avec les exceptions
// Tester un pop d'une pile vide (exception)
// ...

// Vous devez impl�menter tous les tests visant � mettre � l'�preuve votre structure.
// Vous pouvez utiliser la technique de votre choix pour la génération des tests.
}
;
}