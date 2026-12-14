package adt

import "io"

// ListNode is an element of a List.
type ListNode[T comparable] struct {
	value T
	next  *ListNode[T]
	prev  *ListNode[T]
}

func (n *ListNode[T]) Value() T           { return n.value }
func (n *ListNode[T]) SetValue(value T)   { n.value = value }
func (n *ListNode[T]) Next() *ListNode[T] { return n.next }
func (n *ListNode[T]) Prev() *ListNode[T] { return n.prev }

type List[T comparable] struct {
	head *ListNode[T]
	tail *ListNode[T]
	size int
}

func (l *List[T]) Len() int           { return l.size }
func (l *List[T]) Empty() bool        { return l.head == nil }
func (l *List[T]) Head() *ListNode[T] { return l.head }
func (l *List[T]) Tail() *ListNode[T] { return l.tail }

func (l *List[T]) PushFront(value T) {
	l.insertBetween(nil, l.head, value)
}

func (l *List[T]) PushBack(value T) {
	l.insertBetween(l.tail, nil, value)
}

func (l *List[T]) insertBetween(previous, next *ListNode[T], value T) {
	node := &ListNode[T]{value: value, prev: previous, next: next}
	if previous == nil {
		l.head = node
	} else {
		previous.next = node
	}
	if next == nil {
		l.tail = node
	} else {
		next.prev = node
	}
	l.size++
}

func (l *List[T]) hasNode(target *ListNode[T]) bool {
	for node := l.head; node != nil; node = node.next {
		if node == target {
			return true
		}
	}
	return false
}

func (l *List[T]) InsertBefore(node *ListNode[T], value T) bool {
	if !l.hasNode(node) {
		return false
	}
	l.insertBetween(node.prev, node, value)
	return true
}

func (l *List[T]) InsertAfter(node *ListNode[T], value T) bool {
	if !l.hasNode(node) {
		return false
	}
	l.insertBetween(node, node.next, value)
	return true
}

func (l *List[T]) unlink(node *ListNode[T]) (T, bool) {
	if node == nil {
		var zero T
		return zero, false
	}
	if node.prev == nil {
		l.head = node.next
	} else {
		node.prev.next = node.next
	}
	if node.next == nil {
		l.tail = node.prev
	} else {
		node.next.prev = node.prev
	}
	node.next = nil
	node.prev = nil
	l.size--
	return node.value, true
}

func (l *List[T]) PopFront() (T, bool) {
	return l.unlink(l.head)
}

func (l *List[T]) PopBack() (T, bool) {
	return l.unlink(l.tail)
}

func (l *List[T]) RemoveBefore(node *ListNode[T]) (T, bool) {
	if !l.hasNode(node) {
		var zero T
		return zero, false
	}
	return l.unlink(node.prev)
}

func (l *List[T]) RemoveAfter(node *ListNode[T]) (T, bool) {
	if !l.hasNode(node) {
		var zero T
		return zero, false
	}
	return l.unlink(node.next)
}

func (l *List[T]) Find(value T) *ListNode[T] {
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			return node
		}
	}
	return nil
}

func (l *List[T]) Contains(value T) bool { return l.Find(value) != nil }

func (l *List[T]) RemoveByValue(value T) int {
	removed := 0
	for node := l.head; node != nil; {
		next := node.next
		if node.value == value {
			l.unlink(node)
			removed++
		}
		node = next
	}
	return removed
}

func (l *List[T]) Values() []T {
	values := make([]T, 0, l.size)
	for node := l.head; node != nil; node = node.next {
		values = append(values, node.value)
	}
	return values
}

func (l *List[T]) Clear() { *l = List[T]{} }

// Clone copies the list's nodes and their values.
func (l *List[T]) Clone() *List[T] {
	cloned := new(List[T])
	for node := l.head; node != nil; node = node.next {
		cloned.PushBack(node.value)
	}
	return cloned
}

// Swap exchanges the contents of two lists.
func (l *List[T]) Swap(other *List[T]) {
	if other != nil {
		*l, *other = *other, *l
	}
}

func (l *List[T]) Print(out io.Writer) error {
	return printList(out, "DLL:", l.Values())
}
