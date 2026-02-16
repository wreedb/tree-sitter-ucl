import XCTest
import SwiftTreeSitter
import TreeSitterUcl

final class TreeSitterUclTests: XCTestCase {
    func testCanLoadGrammar() throws {
        let parser = Parser()
        let language = Language(language: tree_sitter_ucl())
        XCTAssertNoThrow(try parser.setLanguage(language),
                         "Error loading Ucl grammar")
    }
}
