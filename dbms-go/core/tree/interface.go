package tree

import (
	"dbms-go/core/common"
)

// заполнить дерево из файла: # — пустая ячейка
func Load(t *Tree, items []string) {
	for i, item := range items {
		if item != empty {
			insertAt(t, i, item)
		}
	}
}

func Print(t *Tree) string { return toString(t) }

func ToText(t *Tree) string { return toText(t) }

func boolText(ok bool) string {
	if ok {
		return "TRUE"
	}
	return "FALSE"
}

func Command(t *Tree, cmd string, args []string) string {
	switch cmd {
	case "TINSERT":
		common.NeedArgs(args, 1, "TINSERT имя значение")
		insert(t, args[0])
		return args[0]
	case "TINSERTAT":
		common.NeedArgs(args, 2, "TINSERTAT имя индекс значение")
		insertAt(t, common.ToIndex(args[0]), args[1])
		return args[1]
	case "TGET":
		common.NeedArgs(args, 1, "TGET имя значение")
		return boolText(contains(t, args[0]))
	case "TISCOMPLETE":
		common.NeedArgs(args, 0, "TISCOMPLETE имя")
		return boolText(isComplete(t))
	case "TISFULL":
		common.NeedArgs(args, 0, "TISFULL имя")
		return boolText(isFull(t))
	case "TDRAW":
		common.NeedArgs(args, 0, "TDRAW имя")
		return drawUpright(t)
	}
	common.Fail("неизвестная команда " + cmd)
	return ""
}
