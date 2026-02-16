package tree_sitter_ucl_test

import (
	"testing"

	tree_sitter "github.com/tree-sitter/go-tree-sitter"
	tree_sitter_ucl "codeberg.org/wreedb/tree-sitter-ucl/bindings/go"
)

func TestCanLoadGrammar(t *testing.T) {
	language := tree_sitter.NewLanguage(tree_sitter_ucl.Language())
	if language == nil {
		t.Errorf("Error loading Ucl grammar")
	}
}
