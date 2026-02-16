/// <reference types="tree-sitter-cli/dsl" />
// @ts-check

const sep1 = (rule, separator) => {
    return seq(rule, repeat(seq(separator, rule)));
};

const sep = (rule, separator) => {
    return optional(sep1(rule, separator));
};

module.exports = grammar({
    name: "ucl",

    externals: $ => [
        $.heredoc_start,
        $.heredoc_content,
        $.heredoc_end
    ],

    extras: $ =>  [/\s|\\\r?\n/, $.comment],

    rules: {

        document: $ => optional(repeat1(choice($.pair, $.macro))),

        heredoc: $ => seq(
            $.heredoc_start,
            optional($.heredoc_content),
            $.heredoc_end
        ),

        value: $ => choice(
            $.map,
            $.list,
            $.number,
            $.string,
            $.boolean,
            $.null,
        ),


        pair: $ => choice(
            seq(
                field('key', $.multi_key),
                field('value', choice($.map, $.list)),
                optional(';')
            ),
            seq(
                field('key', $.single_key),
                $._assign,
                field('value', $.value),
                optional(';')
            )
        ),

        multi_key: $ => seq(
            choice($.name, $.dq_string),
            repeat1(choice($.name, $.dq_string))
        ),

        single_key: $ => seq(
            choice($.dq_string, $.name),
        ),

        _assign: $ => choice(token('='), token(':')),

        list: $ => seq(
            '[',
            field('element', optional(repeat1(seq($.value, optional(';'))))),
            ']'
        ),

        map: $ => seq(
            '{',
            optional(repeat1($.pair)),
            '}'
        ),

        name: $ => /[A-Za-z_][A-Za-z0-9\-\_\.]*/,
        macro_name: $ => /.[A-Za-z_][A-Za-z0-9\-\_\.]*/,

        parameter: $ => seq(
            choice($.name, $.sq_string, $.dq_string),
            choice(':', '='),
            $.value
        ),

        parameter_list: $ => seq(
            '(',
            optional(sep1($.parameter, choice(token(','), token('\n'), token(';')))),
            ')'
        ),

        macro: $ => seq(
            $.macro_name,
            optional($.parameter_list),
            $.value,
            optional(';')
        ),

        number: $ => /([-+]?(\d+(\.\d*)?([eE][-+]?\d+)?|\.\d+([eE][-+]?\d+)?))([kKmMgG]([bB])?|[sSdDwW]|[yY](year)?|min)?/,

        comment: $ => choice(
            /#.*/,
            /\/\*[\s\S]*?\*\//
        ),

        sq_string: $ => seq("'", optional(/[^'\n\r;]+/), "'"),
        dq_string: $ => seq('"', optional(/[^"\n\r;]+/), '"'),

        string: $ => choice(
            $.heredoc,
            $.sq_string,
            $.dq_string,
            /[^\s"'=:<\n\r\[\]\{\}\(\),;][^"'\n\r\[\]\{\}\(\),;]*/
        ),

        boolean: $ => choice(
            token('true'),
            token('yes'),
            token('on'),
            token('false'),
            token('no'),
            token('off')
        ),

        null: $ => token('null'),
    }
});
