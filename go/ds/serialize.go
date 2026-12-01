package ds

import (
	"bytes"
	"encoding/binary"
	"fmt"
	"io"
	"os"
	"strings"
)

const maxItems = 1000000

func writeFile(path, kind string, data []int32, bin bool) error {
	if len(data) > maxItems {
		return fmt.Errorf("too many elements")
	}
	var b bytes.Buffer
	fmt.Fprintf(&b, "LR3/1 %s\n", kind)
	if bin {
		_ = binary.Write(&b, binary.LittleEndian, uint32(len(data)))
		for _, v := range data {
			_ = binary.Write(&b, binary.LittleEndian, v)
		}
	} else {
		fmt.Fprintln(&b, len(data))
		for _, v := range data {
			fmt.Fprintln(&b, v)
		}
	}
	return os.WriteFile(path, b.Bytes(), 0600)
}
func readFile(path, kind string, bin bool) ([]int32, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	// LimitReader ограничивает память даже для повреждённого файла.
	raw, err := io.ReadAll(io.LimitReader(f, 16000001))
	if err != nil {
		return nil, err
	}
	if len(raw) > 16000000 {
		return nil, fmt.Errorf("file too large")
	}
	header := []byte("LR3/1 " + kind + "\n")
	if !bytes.HasPrefix(raw, header) {
		return nil, fmt.Errorf("wrong type or version")
	}
	r := bytes.NewReader(raw[len(header):])
	var n uint32
	if bin {
		err = binary.Read(r, binary.LittleEndian, &n)
	} else {
		_, err = fmt.Fscan(r, &n)
	}
	if err != nil || n > maxItems {
		return nil, fmt.Errorf("invalid size")
	}
	out := make([]int32, n)
	for i := range out {
		if bin {
			err = binary.Read(r, binary.LittleEndian, &out[i])
		} else {
			_, err = fmt.Fscan(r, &out[i])
		}
		if err != nil {
			return nil, fmt.Errorf("invalid value: %w", err)
		}
	}
	rest, _ := io.ReadAll(r)
	if (!bin && strings.TrimSpace(string(rest)) != "") || (bin && len(rest) != 0) {
		return nil, fmt.Errorf("trailing data")
	}
	return out, nil
}
