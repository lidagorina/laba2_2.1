package flist

import (
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestPushHead(t *testing.T) {
	l := &FList{}
	pushHead(l, "b")
	assert.Equal(t, "b", toText(l))
	pushHead(l, "a")
	assert.Equal(t, "a b", toText(l))
	assert.Equal(t, 2, l.size)
}

func TestPushTail(t *testing.T) {
	l := &FList{}
	pushTail(l, "a")
	assert.True(t, l.head == l.tail)
	pushTail(l, "b")
	assert.Equal(t, "a b", toText(l))
	assert.Equal(t, "b", l.tail.value)
}

func TestInsertBefore(t *testing.T) {
	l := &FList{}
	pushTail(l, "b")
	insertBefore(l, "b", "a")
	assert.Equal(t, "a b", toText(l))
	insertBefore(l, "b", "x")
	assert.Equal(t, "a x b", toText(l))
	assert.Panics(t, func() { insertBefore(l, "z", "y") })
}

func TestInsertAfter(t *testing.T) {
	l := &FList{}
	pushTail(l, "a")
	insertAfter(l, "a", "c")
	assert.Equal(t, "c", l.tail.value)
	insertAfter(l, "a", "b")
	assert.Equal(t, "a b c", toText(l))
	assert.Panics(t, func() { insertAfter(l, "z", "y") })
}

func TestDelHead(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b"})
	assert.Equal(t, "a", delHead(l))
	assert.Equal(t, "b", delHead(l))
	assert.Panics(t, func() { delHead(l) })
}

func TestDelTail(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b"})
	assert.Equal(t, "b", delTail(l))
	assert.Equal(t, "a", l.tail.value)
	delTail(l)
	assert.Panics(t, func() { delTail(l) })
}

func TestDelBefore(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b", "c"})
	assert.Equal(t, "b", delBefore(l, "c"))
	assert.Equal(t, "a", delBefore(l, "c"))
	assert.Panics(t, func() { delBefore(l, "c") })
}

func TestDelAfter(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b", "c"})
	assert.Equal(t, "b", delAfter(l, "a"))
	assert.Equal(t, "c", delAfter(l, "a"))
	assert.Panics(t, func() { delAfter(l, "a") })
}

func TestDelValue(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b", "c"})
	assert.Equal(t, "b", delValue(l, "b"))
	assert.Equal(t, "a c", toText(l))
	assert.Panics(t, func() { delValue(l, "z") })
}

func TestFind(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b", "c"})
	assert.Equal(t, 0, find(l, "a"))
	assert.Equal(t, 2, find(l, "c"))
	assert.Equal(t, -1, find(l, "z"))
}

func TestGet(t *testing.T) {
	l := &FList{}
	Load(l, []string{"a", "b", "c"})
	assert.Equal(t, "a", get(l, 0))
	assert.Equal(t, "c", get(l, 2))
	assert.Panics(t, func() { get(l, 3) })
}

func TestPrint(t *testing.T) {
	l := &FList{}
	assert.Equal(t, "(пусто)", Print(l))
	pushTail(l, "a")
	assert.Equal(t, "a", Print(l))
	pushTail(l, "b")
	assert.Equal(t, "a -> b", Print(l))
}

func TestPrintReverse(t *testing.T) {
	l := &FList{}
	assert.Equal(t, "(пусто)", printReverse(l))
	pushTail(l, "a")
	assert.Equal(t, "a", printReverse(l))
	pushTail(l, "b")
	assert.Equal(t, "b -> a", printReverse(l))
}

func TestToText(t *testing.T) {
	l := &FList{}
	assert.Equal(t, "", ToText(l))
	pushTail(l, "a")
	assert.Equal(t, "a", ToText(l))
	pushTail(l, "b")
	assert.Equal(t, "a b", ToText(l))
}

func TestLoad(t *testing.T) {
	l := &FList{}
	Load(l, []string{})
	assert.Equal(t, 0, l.size)
	Load(l, []string{"a", "b"})
	assert.Equal(t, 2, l.size)
	assert.Equal(t, "b", l.tail.value)
}

func TestCommand(t *testing.T) {
	l := &FList{}
	Command(l, "FPUSH", []string{"b"})
	Command(l, "FPUSHHEAD", []string{"a"})
	Command(l, "FPUSHTAIL", []string{"d"})
	Command(l, "FINSERTBEFORE", []string{"d", "c"})
	Command(l, "FINSERTAFTER", []string{"d", "e"})
	assert.Equal(t, "e -> d -> c -> b -> a", Command(l, "FPRINTREV", nil))
	Command(l, "FDELBEFORE", []string{"c"})
	Command(l, "FDELAFTER", []string{"c"})
	Command(l, "FDELHEAD", nil)
	Command(l, "FDELTAIL", nil)
	assert.Equal(t, "0", Command(l, "FFIND", []string{"c"}))
	Command(l, "FGET", []string{"0"})
	Command(l, "FDEL", []string{"c"})
	assert.Panics(t, func() { Command(l, "FFOO", nil) })
}

func BenchmarkPushTail(b *testing.B) {
	for i := 0; i < b.N; i++ {
		list := &FList{}
		for j := 0; j < 1000; j++ {
			pushTail(list, "x")
		}
	}
}

func BenchmarkFind(b *testing.B) {
	list := &FList{}
	for j := 0; j < 1000; j++ {
		pushTail(list, "x")
	}
	pushTail(list, "last")
	for i := 0; i < b.N; i++ {
		find(list, "last")
	}
}
