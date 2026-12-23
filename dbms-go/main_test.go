package main

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestRunCommand(t *testing.T) {
	assert.Equal(t, "OK", runCommand("MCREATE arr"))
	assert.Equal(t, "a", runCommand("MPUSH arr a"))
	assert.Equal(t, "x", runCommand("FPUSH fl x"))
	assert.Equal(t, "y", runCommand("LPUSH dl y"))
	assert.Equal(t, "s", runCommand("spush st s"))
	assert.Equal(t, "q", runCommand("QPUSH qu q"))
	assert.Equal(t, "10", runCommand("TINSERT tr 10"))
	assert.Equal(t, "1", runCommand("HSET h k 1"))
	assert.Equal(t, "TRUE", runCommand("ISMEMBER tr 10"))
	for _, name := range []string{"arr", "fl", "dl", "st", "qu", "tr", "h"} {
		assert.NotEmpty(t, runCommand("PRINT "+name))
	}
	assert.Panics(t, func() { runCommand("PRINT nosuch") })
	assert.Panics(t, func() { runCommand("SPOP nosuch") })
	assert.Panics(t, func() { runCommand("HELLO x") })
	assert.Panics(t, func() { runCommand("SPUSH arr x") })
	assert.Panics(t, func() { runCommand("MCREATE arr") })
	assert.Panics(t, func() { runCommand("X") })
}

func TestFile(t *testing.T) {
	os.WriteFile("test_main.data", []byte("ARRAY a 1 2\nFLIST f 1\nDLIST d 1\nSTACK s 2 1\nQUEUE q 1\nTREE t A B # D\nHASH h k v\n\n"), 0644)
	loadFile("test_main.data")
	assert.Equal(t, "TREE t A B # D\n", makeLine("TREE", "t", "A B # D"))
	assert.Equal(t, "STACK e\n", makeLine("STACK", "e", ""))
	text := allToText()
	assert.Contains(t, text, "ARRAY a 1 2\n")
	assert.Contains(t, text, "HASH h k v\n")
	assert.Contains(t, text, "TREE t A B # D\n")
	saveFile("test_main.data")
	data, _ := os.ReadFile("test_main.data")
	assert.Equal(t, text, string(data))
	os.Remove("test_main.data")
	loadFile("no_such_file.data")
}
