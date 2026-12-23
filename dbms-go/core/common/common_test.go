package common

import (
	"testing"

	"github.com/stretchr/testify/assert"
)

func init() { Exit = func(int) { panic("exit") } }

func TestToIndex(t *testing.T) {
	assert.Equal(t, 0, ToIndex("0"))
	assert.Equal(t, 125, ToIndex("125"))
	assert.Panics(t, func() { ToIndex("12a") })
}

func TestNeedArgs(t *testing.T) {
	assert.NotPanics(t, func() { NeedArgs([]string{"a"}, 1, "") })
	assert.Panics(t, func() { NeedArgs([]string{}, 1, "") })
	assert.Panics(t, func() { NeedArgs([]string{"a", "b"}, 1, "") })
}

func TestFail(t *testing.T) {
	assert.Panics(t, func() { Fail("проверка") })
	assert.Panics(t, func() { Fail("") })
	assert.Panics(t, func() { ToIndex("") })
}
