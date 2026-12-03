package adt

import (
	"errors"
	"slices"
)

var ErrIndex = errors.New("array index out of range")

type Array[T any] struct {
	data []T
}

func NewArray[T any](values ...T) *Array[T] {
	return &Array[T]{data: slices.Clone(values)}
}

func (a *Array[T]) Len() int { return len(a.data) }

func (a *Array[T]) Reserve(capacity int) {
	if capacity > cap(a.data) {
		a.data = slices.Grow(a.data, capacity-len(a.data))
	}
}

func (a *Array[T]) Push(value T) { a.data = append(a.data, value) }

func (a *Array[T]) Insert(index int, value T) error {
	if index < 0 || index > len(a.data) {
		return ErrIndex
	}
	a.data = slices.Insert(a.data, index, value)
	return nil
}

func (a *Array[T]) Get(index int) (T, error) {
	if index < 0 || index >= len(a.data) {
		var zero T
		return zero, ErrIndex
	}
	return a.data[index], nil
}

func (a *Array[T]) Set(index int, value T) error {
	if index < 0 || index >= len(a.data) {
		return ErrIndex
	}
	a.data[index] = value
	return nil
}

func (a *Array[T]) Delete(index int) error {
	if index < 0 || index >= len(a.data) {
		return ErrIndex
	}
	a.data = slices.Delete(a.data, index, index+1)
	return nil
}

func (a *Array[T]) Clear() { a.data = nil }

func (a *Array[T]) Values() []T { return append([]T{}, a.data...) }
