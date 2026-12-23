/* Пакет tree — Complete Binary Tree (команды на букву T).

левый потомок в ячейке 2*i+1
правый потомок в ячейке 2*i+2
родитель в ячейке (i-1)/2 */

package tree

import (
	"strconv"
	"strings"

	"dbms-go/core/common"
)

const empty = "#" // пустая ячейка

type TNode struct {
	value string
	left  *TNode
	right *TNode
}

type Tree struct {
	root *TNode
}

// Узел в ячейке i (или nil)
func nodeAt(t *Tree, i int) *TNode {
	if i == 0 {
		return t.root
	}
	parent := nodeAt(t, (i-1)/2)
	if parent == nil {
		return nil
	}
	if i%2 == 1 {
		return parent.left
	}
	return parent.right
}

func has(t *Tree, i int) bool {
	return nodeAt(t, i) != nil
}

// Самый большой номер узла в поддереве
func lastIndex(node *TNode, i int) int {
	if node == nil {
		return -1
	}
	best := i
	if l := lastIndex(node.left, 2*i+1); l > best {
		best = l
	}
	if r := lastIndex(node.right, 2*i+2); r > best {
		best = r
	}
	return best
}

func count(t *Tree) int {
	return lastIndex(t.root, 0) + 1
}

// новый узел на место с номером i
func attach(t *Tree, i int, value string) {
	node := &TNode{value: value}
	if i == 0 {
		t.root = node
	} else if i%2 == 1 {
		nodeAt(t, (i-1)/2).left = node
	} else {
		nodeAt(t, (i-1)/2).right = node
	}
}

// Вставка в первую свободную ячейку (по уровням, слева направо)
func insert(t *Tree, value string) {
	if value == empty {
		common.Fail("значение '#' занято под пустые ячейки")
	}
	for i := 0; i <= count(t); i++ {
		if !has(t, i) && (i == 0 || has(t, (i-1)/2)) {
			attach(t, i, value)
			return
		}
	}
}

// Вставка на конкретное место
func insertAt(t *Tree, index int, value string) {
	if value == empty {
		common.Fail("значение '#' занято под пустые ячейки")
	}
	if has(t, index) {
		common.Fail("ячейка " + strconv.Itoa(index) + " уже занята")
	}
	if index > 0 && !has(t, (index-1)/2) {
		common.Fail("у ячейки " + strconv.Itoa(index) + " нет родителя")
	}
	attach(t, index, value)
}

// O(n)
func contains(t *Tree, value string) bool {
	for i := 0; i < count(t); i++ {
		if has(t, i) && nodeAt(t, i).value == value {
			return true
		}
	}
	return false
}

func isComplete(t *Tree) bool {
	emptySeen := false
	for i := 0; i < count(t); i++ {
		if !has(t, i) {
			emptySeen = true
		} else if emptySeen {
			return false
		}
	}
	return true
}

func isFull(t *Tree) bool {
	for i := 0; i < count(t); i++ {
		if has(t, i) && has(t, 2*i+1) != has(t, 2*i+2) {
			return false
		}
	}
	return true
}

// Рисуем дерево
func drawUpright(t *Tree) string {
	if !has(t, 0) {
		return "(пусто)"
	}
	height := 0 // число уровней
	for (1<<height)-1 < count(t) {
		height++
	}
	width := 1 // ширина самого длинного значения
	for i := 0; i < count(t); i++ {
		if has(t, i) && len(nodeAt(t, i).value) > width {
			width = len(nodeAt(t, i).value)
		}
	}
	slot := width + 2
	lineLen := (1 << (height - 1)) * slot
	out := ""
	for level := 0; level < height; level++ {
		first := (1 << level) - 1
		span := 1 << (height - 1 - level)
		values := []byte(strings.Repeat(" ", lineLen))
		branches := []byte(strings.Repeat(" ", lineLen))
		for j := 0; j < (1 << level); j++ {
			i := first + j
			if !has(t, i) {
				continue
			}
			center := (2*j + 1) * span * slot / 2
			v := nodeAt(t, i).value
			copy(values[center-len(v)/2:], v)
			step := span * slot / 4
			if has(t, 2*i+1) {
				branches[center-step] = '/'
			}
			if has(t, 2*i+2) {
				branches[center+step] = '\\'
			}
		}
		b := strings.TrimRight(string(branches), " ")
		out += strings.TrimRight(string(values), " ") + "\n"
		if level+1 < height && b != "" {
			out += b + "\n"
		}
	}
	return out
}

func toString(t *Tree) string {
	if !has(t, 0) {
		return "(пусто)"
	}
	return t.root.value + " [0]\n\n" + drawUpright(t) + "По уровням: " + toText(t)
}

// Для файла: ячейки по порядку, # — пусто
func toText(t *Tree) string {
	items := []string{}
	for i := 0; i < count(t); i++ {
		if has(t, i) {
			items = append(items, nodeAt(t, i).value)
		} else {
			items = append(items, empty)
		}
	}
	return strings.Join(items, " ")
}
