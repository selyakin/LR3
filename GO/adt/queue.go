package adt

type forwardNode[T any] struct {
	value T
	next  *forwardNode[T]
}

type Queue[T any] struct {
	head *forwardNode[T]
	tail *forwardNode[T]
	size int
}

func (q *Queue[T]) Len() int { return q.size }

func (q *Queue[T]) Empty() bool { return q.head == nil }

func (q *Queue[T]) Push(value T) {
	node := &forwardNode[T]{value: value}
	if q.tail == nil {
		q.head = node
	} else {
		q.tail.next = node
	}
	q.tail = node
	q.size++
}

func (q *Queue[T]) Pop() (T, bool) {
	value, ok := q.Front()
	if !ok {
		return value, false
	}
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	q.size--
	return value, true
}

func (q *Queue[T]) Front() (T, bool) {
	if q.Empty() {
		var zero T
		return zero, false
	}
	return q.head.value, true
}

func (q *Queue[T]) Values() []T {
	values := make([]T, 0, q.size)
	for node := q.head; node != nil; node = node.next {
		values = append(values, node.value)
	}
	return values
}

func (q *Queue[T]) Clear() { *q = Queue[T]{} }
