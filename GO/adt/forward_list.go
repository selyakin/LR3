package adt

type forwardNode[T any] struct {
	value T
	next  *forwardNode[T]
}

type ForwardList[T comparable] struct {
	head *forwardNode[T]
	tail *forwardNode[T]
	size int
}

func (l *ForwardList[T]) Len() int { return l.size }

func (l *ForwardList[T]) PushFront(value T) {
	l.head = &forwardNode[T]{value: value, next: l.head}
	if l.tail == nil {
		l.tail = l.head
	}
	l.size++
}

func (l *ForwardList[T]) PushBack(value T) {
	node := &forwardNode[T]{value: value}
	if l.tail == nil {
		l.head = node
	} else {
		l.tail.next = node
	}
	l.tail = node
	l.size++
}

func (l *ForwardList[T]) PopFront() (T, bool) {
	if l.head == nil {
		var zero T
		return zero, false
	}
	value := l.head.value
	l.head = l.head.next
	if l.head == nil {
		l.tail = nil
	}
	l.size--
	return value, true
}

func (l *ForwardList[T]) PopBack() (T, bool) {
	if l.head == l.tail {
		return l.PopFront()
	}
	previous := l.head
	for previous.next != l.tail {
		previous = previous.next
	}
	value := l.tail.value
	previous.next = nil
	l.tail = previous
	l.size--
	return value, true
}

func (l *ForwardList[T]) Contains(value T) bool {
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			return true
		}
	}
	return false
}

func (l *ForwardList[T]) RemoveByValue(value T) int {
	removed := 0
	var previous *forwardNode[T]
	for node := l.head; node != nil; node = node.next {
		if node.value != value {
			previous = node
			continue
		}
		if previous == nil {
			l.head = node.next
		} else {
			previous.next = node.next
		}
		if node == l.tail {
			l.tail = previous
		}
		removed++
	}
	l.size -= removed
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
