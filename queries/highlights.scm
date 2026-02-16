(name) @keyword
(number) @number
(boolean) @boolean
(null) @null
(string) @string
(comment) @comment

(heredoc_start) @punctuation.delimiter
(heredoc_content) @string
(heredoc_end) @punctuation.delimiter

(pair
  key: (single_key
    (dq_string) @string.special))
(pair
  key: (multi_key
    (dq_string) @string.special))

(macro_name) @function.macro
; (pair
;   key: (single_key
;     (name) @constant))
;
; (pair
;   key: (multi_key
;     (name) @constant))

["[" "]" "{" "}"] @punctuation.bracket
["=" ":"] @operator
