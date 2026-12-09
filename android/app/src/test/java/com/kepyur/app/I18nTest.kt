package com.kepyur.app

import org.junit.After
import org.junit.Assert.assertEquals
import org.junit.Test

class I18nTest {
    private val names = Regex("\\{(\\w+)\\}")
    private fun namesOf(s: String) = names.findAll(s).map { it.groupValues[1] }.sorted().toList()

    @After fun english() { I18n.ja = false }

    @Test fun englishByDefaultInTests() {
        I18n.ja = false
        assertEquals("seen 5s ago", tr("seen {n}s ago", "n" to 5))
        assertEquals("not in the dictionary", tr("not in the dictionary"))
    }

    @Test fun japanese() {
        I18n.ja = true
        assertEquals("信号が途切れました", tr("Signal lost"))
        assertEquals("5 秒前に検出", tr("seen {n}s ago", "n" to 5))
        assertEquals("not in the dictionary", tr("not in the dictionary"))
    }

    // every Japanese text fills the same {names} as its English one
    @Test fun placeholders() {
        for ((en, ja) in I18n.japanese) assertEquals(en, namesOf(en), namesOf(ja))
    }
}
