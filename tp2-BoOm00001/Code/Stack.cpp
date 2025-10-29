#include "stdafx.h"
#include "Stack.h"
#include <iostream>

Stack::Stack()
  : DataStructure()
{

}

Stack::Stack(const Stack& source)
{
    const Node* currentNodeFromSource = source.getFirstNode();
    Node* prevNode = nullptr; 

    setFirstNode(nullptr); 
// prof
// Ne fonctionne pas. Tu auras la pile en ordre inverse.
    while (currentNodeFromSource != nullptr)
    {
        Node* newNode = new Node();
        newNode->setContent(currentNodeFromSource->getContent());
        newNode->setNext(nullptr);

        if (prevNode == nullptr) 
        {
            setFirstNode(newNode);
        }
        else
        {
            prevNode->setNext(newNode);
        }

        prevNode = newNode;
        currentNodeFromSource = currentNodeFromSource->getNext();
    }
}



void Stack::push(const Content& content)
{
    Node* newNode = new Node();
    newNode->setContent(content);
    newNode->setNext(getFirstNode());
    setFirstNode(newNode);
}

void Stack::pop() {
    if (isEmpty())
    {
        throw std::runtime_error("Empty Stack");
    }

    Node* temp = getFirstNode();
    setFirstNode(temp->getNext());
    delete temp;
}

Stack::~Stack()
{
    // prof
    // Fallait appeler clear() ici
    // SP-1
    while (!isEmpty())
    {
        pop();
    }

}

bool Stack::operator==(const Stack& Stack) const
{
  //TODO : Surcharge de l'op�rateur == selon les sp�cifications
  const Node* current = getFirstNode();
  const Node* otherCurrent = Stack.getFirstNode();
  while (current != nullptr && otherCurrent != nullptr)
  {
    if (current->getContent() != otherCurrent->getContent())
    {
      return false;
    }
    current = current->getNext();
    otherCurrent = otherCurrent->getNext();
  }
  return current == nullptr && otherCurrent == nullptr;
}

void Stack::clear()
{
    while (!isEmpty())
    {
        pop();
    }
}
const Content& Stack::top() const
{
    if (isEmpty())
    {
        throw std::runtime_error("Empty Stack");

    }
    return getFirstNode()->getContent();
}


void Stack::display() const
{
    const Node* currentNode = getFirstNode();

    if (currentNode == nullptr)
    {
        std::cout << "The stack is empty." << std::endl;
        return;
    }

    std::cout << "The stack contents:" << std::endl;
    while (currentNode != nullptr) 
    {
        currentNode->getContent().display();
        currentNode = currentNode->getNext();
    }
}

