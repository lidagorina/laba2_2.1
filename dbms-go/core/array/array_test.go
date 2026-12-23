package array

import (
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestPush(t *testing.T) {
	a := &Array{}
	push(a, "a")
	assert.Equal(t, 1, a.size)
	for i := 0; i < 9; i++ {
		push(a, "x")
	}
	assert.Equal(t, 10, a.size)
	assert.Equal(t, "x", get(a, 9))
}

func TestInsert(t *testing.T) {
	a := &Array{}
	insert(a, 0, "b")
	insert(a, 0, "a")
	assert.Equal(t, "a b", toText(a))
	insert(a, 2, "c")
	assert.Equal(t, "a b c", toText(a))
	assert.Panics(t, func() { insert(a, 5, "x") })
}

func TestGet(t *testing.T) {
	a := &Array{}
	Load(a, []string{"a", "b"})
	assert.Equal(t, "a", get(a, 0))
	assert.Equal(t, "b", get(a, 1))
	assert.Panics(t, func() { get(a, 2) })
}

func TestSet(t *testing.T) {
	a := &Array{}
	push(a, "a")
	set(a, 0, "z")
	assert.Equal(t, "z", get(a, 0))
	assert.Equal(t, 1, a.size)
	assert.Panics(t, func() { set(a, 1, "x") })
}

func TestRemove(t *testing.T) {
	a := &Array{}
	Load(a, []string{"a", "b", "c"})
	assert.Equal(t, "b", remove(a, 1))
	assert.Equal(t, "a c", toText(a))
	assert.Panics(t, func() { remove(a, 2) })
}

func TestPrint(t *testing.T) {
	a := &Array{}
	assert.Equal(t, "[]", Print(a))
	push(a, "a")
	assert.Equal(t, "[a]", Print(a))
	push(a, "b")
	assert.Equal(t, "[a, b]", Print(a))
}

func TestToText(t *testing.T) {
	a := &Array{}
	assert.Equal(t, "", ToText(a))
	push(a, "a")
	assert.Equal(t, "a", ToText(a))
	push(a, "b")
	assert.Equal(t, "a b", ToText(a))
}

func TestLoad(t *testing.T) {
	a := &Array{}
	Load(a, []string{})
	assert.Equal(t, 0, a.size)
	Load(a, []string{"a", "b"})
	assert.Equal(t, 2, a.size)
	assert.Equal(t, "b", get(a, 1))
}

func TestCommand(t *testing.T) {
	a := &Array{}
	assert.Equal(t, "OK", Command(a, "MCREATE", nil))
	Command(a, "MPUSH", []string{"x"})
	Command(a, "MINSERT", []string{"0", "y"})
	Command(a, "MSET", []string{"1", "z"})
	assert.Equal(t, "z", Command(a, "MGET", []string{"1"}))
	Command(a, "MDEL", []string{"0"})
	assert.Equal(t, "1", Command(a, "MLEN", nil))
	assert.Panics(t, func() { Command(a, "MFOO", nil) })
}

func BenchmarkPush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		a := &Array{}
		for j := 0; j < 1000; j++ {
			push(a, "x")
		}
	}
}

func BenchmarkInsertHead(b *testing.B) {
	for i := 0; i < b.N; i++ {
		a := &Array{}
		for j := 0; j < 100; j++ {
			insert(a, 0, "x")
		}
	}
}
