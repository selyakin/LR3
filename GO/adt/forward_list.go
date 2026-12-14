package adt

import (
	"fmt"
	"io"
)

// ForwardNode is an element of a ForwardList.
type ForwardNode[T any] struct {
	value T
	next  *ForwardNode[T]
}

func (n *ForwardNode[T]) Value() T              { return n.value }
func (n *ForwardNode[T]) SetValue(value T)      { n.value = value }
func (n *ForwardNode[T]) Next() *ForwardNode[T] { return n.next }

type ForwardList[T comparable] struct {
	head *ForwardNode[T]
	tail *ForwardNode[T]
	size int
}

func (l *ForwardList[T]) Len() int              { return l.size }
func (l *ForwardList[T]) Empty() bool           { return l.head == nil }
func (l *ForwardList[T]) Head() *ForwardNode[T] { return l.head }

func (l *ForwardList[T]) PushFront(value T) {
	l.insertAfter(nil, value)
}

func (l *ForwardList[T]) PushBack(value T) {
	l.insertAfter(l.tail, value)
}

func (l *ForwardList[T]) insertAfter(previous *ForwardNode[T], value T) {
	node := &ForwardNode[T]{value: value}
	if previous == nil {
		node.next = l.head
		l.head = node
	} else {
		node.next = previous.next
		previous.next = node
	}
	if node.next == nil {
		l.tail = node
	}
	l.size++
}

func (l *ForwardList[T]) predecessor(target *ForwardNode[T]) (*ForwardNode[T], bool) {
	var previous *ForwardNode[T]
	for node := l.head; node != nil; node = node.next {
		if node == target {
			return previous, true
		}
		previous = node
	}
	return nil, false
}

func (l *ForwardList[T]) InsertBefore(node *ForwardNode[T], value T) bool {
	previous, found := l.predecessor(node)
	if !found {
		return false
	}
	l.insertAfter(previous, value)
	return true
}

func (l *ForwardList[T]) InsertAfter(node *ForwardNode[T], value T) bool {
	if _, found := l.predecessor(node); !found {
		return false
	}
	l.insertAfter(node, value)
	return true
}

func (l *ForwardList[T]) PopFront() (T, bool) {
	return l.unlinkAfter(nil)
}

func (l *ForwardList[T]) PopBack() (T, bool) {
	if l.head == l.tail {
		return l.PopFront()
	}
	previous, _ := l.predecessor(l.tail)
	return l.unlinkAfter(previous)
}

func (l *ForwardList[T]) unlinkAfter(previous *ForwardNode[T]) (T, bool) {
	link := &l.head
	if previous != nil {
		link = &previous.next
	}
	node := *link
	if node == nil {
		var zero T
		return zero, false
	}
	*link = node.next
	if node == l.tail {
		l.tail = previous
	}
	node.next = nil
	l.size--
	return node.value, true
}

func (l *ForwardList[T]) RemoveBefore(node *ForwardNode[T]) (T, bool) {
	previous, found := l.predecessor(node)
	if !found || previous == nil {
		var zero T
		return zero, false
	}
	beforePrevious, _ := l.predecessor(previous)
	return l.unlinkAfter(beforePrevious)
}

func (l *ForwardList[T]) RemoveAfter(node *ForwardNode[T]) (T, bool) {
	if _, found := l.predecessor(node); !found {
		var zero T
		return zero, false
	}
	return l.unlinkAfter(node)
}

func (l *ForwardList[T]) Find(value T) *ForwardNode[T] {
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			return node
		}
	}
	return nil
}

func (l *ForwardList[T]) Contains(value T) bool { return l.Find(value) != nil }

func (l *ForwardList[T]) RemoveByValue(value T) int {
	removed := 0
	var previous *ForwardNode[T]
	for node := l.head; node != nil; {
		next := node.next
		if node.value != value {
			previous = node
		} else {
			l.unlinkAfter(previous)
			removed++
		}
		node = next
	}
	return removed
}

func (l *ForwardList[T]) Values() []T {
	values := make([]T, 0, l.size)
	for node := l.head; node != nil; node = node.next {
		values = append(values, node.value)
	}
	return values
}

func (l *ForwardList[T]) Clear() { *l = ForwardList[T]{} }

// Clone copies the list's nodes and their values.
func (l *ForwardList[T]) Clone() *ForwardList[T] {
	cloned := new(ForwardList[T])
	for node := l.head; node != nil; node = node.next {
		cloned.PushBack(node.value)
	}
	return cloned
}

// Swap exchanges the contents of two lists.
func (l *ForwardList[T]) Swap(other *ForwardList[T]) {
	if other != nil {
		*l, *other = *other, *l
	}
}

func (l *ForwardList[T]) Print(out io.Writer) error {
	return printList(out, "SLL:", l.Values())
}

func printList[T any](out io.Writer, label string, values []T) error {
	if _, err := fmt.Fprint(out, label, " "); err != nil {
		return err
	}
	for _, value := range values {
		if _, err := fmt.Fprint(out, value, " "); err != nil {
			return err
		}
	}
	_, err := fmt.Fprintln(out)
	return err
}
