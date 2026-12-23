package hash

import (
	"strconv"

	"dbms-go/core/common"
)

// пары ключ-значение идут подряд: key value key value ...
func Load(h *Hash, items []string) {
	for i := 0; i+1 < len(items); i += 2 {
		set(h, items[i], items[i+1])
	}
}

func Print(h *Hash) string { return toString(h) }

func ToText(h *Hash) string { return toText(h) }

func Command(h *Hash, cmd string, args []string) string {
	switch cmd {
	case "HCREATE":
		common.NeedArgs(args, 0, "HCREATE имя")
		return "OK"
	case "HSET":
		common.NeedArgs(args, 2, "HSET имя ключ значение")
		set(h, args[0], args[1])
		return args[1]
	case "HGET":
		common.NeedArgs(args, 1, "HGET имя ключ")
		return get(h, args[0])
	case "HCONTAINS":
		common.NeedArgs(args, 1, "HCONTAINS имя ключ")
		if contains(h, args[0]) {
			return "TRUE"
		}
		return "FALSE"
	case "HDEL":
		common.NeedArgs(args, 1, "HDEL имя ключ")
		return remove(h, args[0])
	case "HSIZE":
		common.NeedArgs(args, 0, "HSIZE имя")
		return strconv.Itoa(h.size)
	}
	common.Fail("неизвестная команда " + cmd)
	return ""
}
