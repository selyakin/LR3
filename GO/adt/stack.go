package adt

type Stack[T any] struct {
	data []T
}

func (s *Stack[T]) Len() int { return len(s.data) }

func (s *Stack[T]) Empty() bool { return len(s.data) == 0 }

func (s *Stack[T]) Push(value T) { s.data = append(s.data, value) }

func (s *Stack[T]) Pop() (T, bool) {
	value, ok := s.Top()
	if !ok {
		return value, false
	}
	last := len(s.data) - 1
	var zero T
	s.data[last] = zero
	s.data = s.data[:last]
	return value, true
}

func (s *Stack[T]) Top() (T, bool) {
	if s.Empty() {
		var zero T
		return zero, false
	}
	return s.data[len(s.data)-1], true
}

func (s *Stack[T]) Values() []T { return append([]T{}, s.data...) }

func (s *Stack[T]) Clear() { s.data = nil }
