package ds

import (
	"bufio"
	"bytes"
	"encoding/binary"
	"fmt"
	"io"
	"os"
	"strconv"
	"strings"
)

const maxStringBytes = 16 * 1024 * 1024

func writeStrings(path, kind string, data []string, bin bool) error {
	if len(data) > maxItems {
		return fmt.Errorf("too many elements")
	}
	total := 0
	for _, s := range data {
		if len(s) > maxStringBytes-total {
			return fmt.Errorf("strings too large")
		}
		total += len(s)
	}
	var out bytes.Buffer
	fmt.Fprintf(&out, "LR3S/1 %s\n", kind)
	size := func(n int) {
		if bin {
			_ = binary.Write(&out, binary.LittleEndian, uint32(n))
		} else {
			fmt.Fprintln(&out, n)
		}
	}
	size(len(data))
	for _, s := range data {
		size(len(s))
		out.WriteString(s)
		if !bin {
			out.WriteByte('\n')
		}
	}
	return os.WriteFile(path, out.Bytes(), 0600)
}
func readStrings(path, kind string, bin bool) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	in := bufio.NewReader(f)
	header, err := in.ReadString('\n')
	if err != nil || header != "LR3S/1 "+kind+"\n" {
		return nil, fmt.Errorf("wrong type or version")
	}
	size := func() (uint64, error) {
		if bin {
			var n uint32
			err := binary.Read(in, binary.LittleEndian, &n)
			return uint64(n), err
		}
		line, err := in.ReadString('\n')
		if err != nil {
			return 0, err
		}
		return strconv.ParseUint(strings.TrimSuffix(line, "\n"), 10, 64)
	}
	n, err := size()
	if err != nil || n > maxItems {
		return nil, fmt.Errorf("invalid count")
	}
	data := make([]string, 0)
	total := uint64(0)
	for i := uint64(0); i < n; i++ {
		length, err := size()
		if err != nil || length > maxStringBytes-total {
			return nil, fmt.Errorf("invalid string size")
		}
		total += length
		b := make([]byte, int(length))
		if _, err = io.ReadFull(in, b); err != nil {
			return nil, err
		}
		if !bin {
			c, err := in.ReadByte()
			if err != nil || c != '\n' {
				return nil, fmt.Errorf("missing delimiter")
			}
		}
		data = append(data, string(b))
	}
	if _, err = in.ReadByte(); err != io.EOF {
		return nil, fmt.Errorf("trailing data")
	}
	return data, nil
}
