package hash

import (
	"strconv"
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestSet(t *testing.T) {
	h := &Hash{}
	set(h, "a", "1")
	assert.Equal(t, "1", get(h, "a"))
	set(h, "a", "2")
	assert.Equal(t, "2", get(h, "a"))
	assert.Panics(t, func() { set(h, "", "x") })
}

func TestRehash(t *testing.T) {
	h := &Hash{}
	for i := 0; i < 100; i++ {
		set(h, "k"+strconv.Itoa(i), strconv.Itoa(i))
	}
	assert.Equal(t, 100, h.size)
	assert.True(t, len(h.buckets) >= 100)
	assert.Equal(t, "77", get(h, "k77"))
}

func TestGet(t *testing.T) {
	h := &Hash{}
	Load(h, []string{"name", "Alice", "city", "Nsk"})
	assert.Equal(t, "Alice", get(h, "name"))
	assert.Equal(t, "Nsk", get(h, "city"))
	assert.Panics(t, func() { get(h, "age") })
}

func TestContains(t *testing.T) {
	h := &Hash{}
	assert.False(t, contains(h, "a"))
	set(h, "a", "1")
	assert.True(t, contains(h, "a"))
	assert.False(t, contains(h, "b"))
}

func TestRemove(t *testing.T) {
	h := &Hash{}
	assert.Panics(t, func() { remove(h, "a") })
	set(h, "a", "1")
	assert.Equal(t, "1", remove(h, "a"))
	assert.False(t, contains(h, "a"))
}

func TestRemoveChain(t *testing.T) {
	h := &Hash{}
	for i := 0; i < 20; i++ {
		set(h, "k"+strconv.Itoa(i), "x")
	}
	assert.Panics(t, func() { remove(h, "nokey") })
	for i := 19; i >= 0; i-- {
		remove(h, "k"+strconv.Itoa(i))
	}
	assert.Equal(t, 0, h.size)
	assert.False(t, contains(h, "k5"))
}

func TestPrint(t *testing.T) {
	h := &Hash{}
	assert.Equal(t, "{}", Print(h))
	set(h, "a", "1")
	assert.Equal(t, "{a: 1}", Print(h))
	set(h, "b", "2")
	assert.Equal(t, 12, len(Print(h)))
}

func TestToText(t *testing.T) {
	h := &Hash{}
	assert.Equal(t, "", ToText(h))
	set(h, "a", "1")
	assert.Equal(t, "a 1", ToText(h))
	set(h, "b", "2")
	assert.Equal(t, 7, len(ToText(h)))
}

func TestLoad(t *testing.T) {
	h := &Hash{}
	Load(h, []string{})
	assert.Equal(t, 0, h.size)
	Load(h, []string{"a", "1", "b", "2"})
	assert.Equal(t, 2, h.size)
	assert.Equal(t, "2", get(h, "b"))
}

func TestCommand(t *testing.T) {
	h := &Hash{}
	assert.Equal(t, "OK", Command(h, "HCREATE", nil))
	Command(h, "HSET", []string{"x", "10"})
	assert.Equal(t, "10", Command(h, "HGET", []string{"x"}))
	assert.Equal(t, "TRUE", Command(h, "HCONTAINS", []string{"x"}))
	assert.Equal(t, "FALSE", Command(h, "HCONTAINS", []string{"y"}))
	assert.Equal(t, "1", Command(h, "HSIZE", nil))
	assert.Equal(t, "10", Command(h, "HDEL", []string{"x"}))
	assert.Panics(t, func() { Command(h, "HFOO", nil) })
}

func BenchmarkSet(b *testing.B) {
	for i := 0; i < b.N; i++ {
		h := &Hash{}
		for j := 0; j < 1000; j++ {
			set(h, strconv.Itoa(j), "x")
		}
	}
}

func BenchmarkGet(b *testing.B) {
	h := &Hash{}
	for j := 0; j < 1000; j++ {
		set(h, strconv.Itoa(j), "x")
	}
	for i := 0; i < b.N; i++ {
		get(h, "500")
	}
}
