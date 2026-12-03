package adt

import "math/bits"

type treeNode struct {
	value int
	left  *treeNode
	right *treeNode
}

type CompleteBinaryTree struct {
	root *treeNode
	size int
}

func (t *CompleteBinaryTree) Len() int { return t.size }

func (t *CompleteBinaryTree) Insert(value int) {
	node := &treeNode{value: value}
	index := t.size + 1
	if t.root == nil {
		t.root = node
	} else {
		parent := t.nodeAt(index / 2)
		if index%2 == 0 {
			parent.left = node
		} else {
			parent.right = node
		}
	}
	t.size++
}

func (t *CompleteBinaryTree) nodeAt(index int) *treeNode {
	node := t.root
	for bit := (1 << (bits.Len(uint(index)) - 1)) >> 1; bit != 0; bit >>= 1 {
		if index&bit == 0 {
			node = node.left
		} else {
			node = node.right
		}
	}
	return node
}

func containsNode(node *treeNode, value int) bool {
	return node != nil && (node.value == value || containsNode(node.left, value) || containsNode(node.right, value))
}

func (t *CompleteBinaryTree) Find(value int) bool { return containsNode(t.root, value) }

func (t *CompleteBinaryTree) IsComplete() bool {
	var pending Queue[*treeNode]
	pending.Push(t.root)
	seenGap := false
	for !pending.Empty() {
		node, _ := pending.Pop()
		if node == nil {
			seenGap = true
			continue
		}
		if seenGap {
			return false
		}
		pending.Push(node.left)
		pending.Push(node.right)
	}
	return true
}

func (t *CompleteBinaryTree) Values() []int {
	values := make([]int, 0, t.size)
	if t.root == nil {
		return values
	}
	var pending Queue[*treeNode]
	pending.Push(t.root)
	for !pending.Empty() {
		node, _ := pending.Pop()
		values = append(values, node.value)
		if node.left != nil {
			pending.Push(node.left)
		}
		if node.right != nil {
			pending.Push(node.right)
		}
	}
	return values
}

func (t *CompleteBinaryTree) Clear() { *t = CompleteBinaryTree{} }
