
/* basic binary search tree to practice vim and dsa implementation */


#include <iostream>
#include <stdexcept>

class Node {

public:
	Node(int value) {
		m_value = value;
		m_left = nullptr;
		m_right = nullptr;
	}

	int m_value;
	Node* m_left;
	Node* m_right;

};

class BinarySearchTree {

	public:
		BinarySearchTree() {
			m_root = nullptr;
		}

		void insert(int value) {
			if (m_root == nullptr) {
				m_root = new Node(value);
				return;
			}

			Node* curr = m_root;
			while (true) {
				if (value == curr->m_value)
					return;
				if (value < curr->m_value) {
					if (curr->m_left != nullptr) {
						curr = curr->m_left;
					} else {
						curr->m_left = new Node(value);
						return;
					}
				} else if (value > curr->m_value) {
					if (curr->m_right != nullptr) {
						curr = curr->m_right;
					} else {
						curr->m_right = new Node(value);
						return;
					}
				}

			}

		}

		void inOrderPrint(Node* currNode) {
			if (currNode == nullptr) {
				return;
			}
			inOrderPrint(currNode->m_left);
			std::cout << currNode->m_value << " ";
			inOrderPrint(currNode->m_right);
		}

		void toTree(int array[], int len) {
			if (len < 1) {
				return;
			}
			for (int i = 0; i < len; ++i) {
				insert(array[i]);
			}
		}

		bool find(int value, Node* currNode) {
			if (currNode == nullptr)
				return false;
			else if (currNode->m_value == value)
				return true;
			else if (value < currNode->m_value)
				return find(value, currNode->m_left);
			else
				return find(value, currNode->m_right);

			
		}

		int min_max(Node* currNode, int n) {
			if (n < 0) {
				if (currNode == nullptr || n == 0)
					throw std::runtime_error("empty");
				while (currNode->m_left != nullptr) {
					currNode = currNode->m_left;
				}
			} else if (n > 0) {
				if (currNode == nullptr || n == 0)
					throw std::runtime_error("empty");
				while (currNode->m_right != nullptr) {
					currNode = currNode->m_right;
				}
			}
			return currNode->m_value;
		}

		Node* m_root;

		~BinarySearchTree() {
			destroy(m_root);
		}

	private:
		void destroy(Node* node) {
			if (node == nullptr) return;
			destroy(node->m_left);
			destroy(node->m_right);
			delete node;
		}

};


int main() {
	BinarySearchTree bst;
	int arr[] = {5, 3, 12, 31, 4};
	bst.toTree(arr, 5);	
	//bst.inOrderPrint(bst.m_root);
	int maxi = bst.min_max(bst.m_root, 1);
	int mini = bst.min_max(bst.m_root, -1);
	std::cout << maxi << ", " << mini << std::endl;
	bool found = bst.find(32, bst.m_root);
	//std::cout << found << std::endl;

	return 0;
}



