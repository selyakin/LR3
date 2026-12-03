package adt

type listNode[T comparable] struct {
	value T
	next  *listNode[T]
	prev  *listNode[T]
}

type List[T comparable] struct {
	head *listNode[T]
	tail *listNode[T]
	size int
}

func (l *List[T]) Len() int { return l.size }

func (l *List[T]) PushFront(value T) {
	node := &listNode[T]{value: value, next: l.head}
	if l.head == nil {
		l.tail = node
	} else {
		l.head.prev = node
	}
	l.head = node
	l.size++
}

func (l *List[T]) PushBack(value T) {
	node := &listNode[T]{value: value, prev: l.tail}
	if l.tail == nil {
		l.head = node
	} else {
		l.tail.next = node
	}
	l.tail = node
	l.size++
}

func (l *List[T]) unlink(node *listNode[T]) {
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
	l.size--
}

func (l *List[T]) PopFront() (T, bool) {
	if l.head == nil {
		var zero T
		return zero, false
	}
	node := l.head
	l.unlink(node)
	return node.value, true
}

func (l *List[T]) PopBack() (T, bool) {
	if l.tail == nil {
		var zero T
		return zero, false
	}
	node := l.tail
	l.unlink(node)
	return node.value, true
}

func (l *List[T]) Contains(value T) bool {
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			return true
		}
	}
	return false
}

func (l *List[T]) RemoveByValue(value T) int {
	removed := 0
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			l.unlink(node)
			removed++
		}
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
