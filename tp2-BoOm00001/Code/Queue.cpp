#include "stdafx.h"
#include "Queue.h"
#include <stdexcept>
#include <iostream>
Queue::Queue()
	: DataStructure()
{
}

Queue::Queue(const Queue &source) : DataStructure()
{
	const Node *currentNode = source.getFirstNode();
	Node *lastNewNode = nullptr;

	// prof
	// Fallait faire un push_back ici
	// SP-1
	while (currentNode != nullptr)
	{
		Node *newNode = new Node();
		newNode->setContent(currentNode->getContent());
		newNode->setNext(nullptr);

		if (getFirstNode() == nullptr)
		{
			setFirstNode(newNode);
		}
		else
		{
			lastNewNode->setNext(newNode);
		}

		lastNewNode = newNode;
		currentNode = currentNode->getNext();
	}
}

void Queue::display() const
{
	const Node *currentNode = getFirstNode();

	if (currentNode == nullptr)
	{
		std::cout << "Queue is empty." << std::endl;
		return;
	}

	std::cout << "Queue contents is:" << std::endl;
	while (currentNode != nullptr)
	{
		currentNode->getContent().display();
		currentNode = currentNode->getNext();
	}
}

void Queue::push_back(const Block &blockValide)
{
	Node *newNode = new Node();
	newNode->setContent(blockValide);
	newNode->setNext(nullptr);

	if (isEmpty())
	{

		setFirstNode(newNode);
	}
	else
	{
		// prof
		// Fallait appeler getLastNode() ici
		// SP-1
		Node *current = getFirstNode();
		while (current->getNext() != nullptr)
		{
			current = current->getNext();
		}
		current->setNext(newNode);
	}
}

void Queue::pop_front()
{
	if (isEmpty())
	{
		throw std::runtime_error("Empty queue");
	}

	Node *firstFirstOut = getFirstNode();
	setFirstNode(firstFirstOut->getNext());
	delete firstFirstOut;
}

Queue::~Queue()
{
	// prof
	// Fallait appeler clear() ici
	// SP-1
	Node *current = getFirstNode();
	while (current != nullptr)
	{
		Node *nodeToDelete = current;
		current = current->getNext();
		delete nodeToDelete;
	}

	setFirstNode(nullptr);
}

bool Queue::operator==(const Queue &queue) const
{
	bool areEquals = size() == queue.size();
	// TODO : Surcharge de l'op�rateur == selon les sp�cifications
	const Node *current = getFirstNode();
	const Node *otherCurrent = queue.getFirstNode();
	while (current != nullptr && otherCurrent != nullptr && areEquals)
	{
		if (current->getContent() != otherCurrent->getContent())
		{
			areEquals = false;
		}
		current = current->getNext();
		otherCurrent = otherCurrent->getNext();
	}
	return areEquals;
}

const Node *Queue::getLastNode() const
{
	const Node *current = getFirstNode();
	if (current != nullptr)
	{
		while (current->getNext() != nullptr)
		{
			current = current->getNext();
		}
	}

	return current;
}

Node *Queue::getLastNode()
{
	Node *current = getFirstNode();
	if (current != nullptr)
	{
		while (current->getNext() != nullptr)
		{
			current = current->getNext();
		}
	}

	return current;
}

const Block &Queue::front() const
{
	if (isEmpty())
	{
		throw std::runtime_error("Empty Queue");
	}
	return getFirstNode()->getContent();
}

void Queue::clear()
{
	while (!isEmpty())
	{
		pop_front();
	}
}
