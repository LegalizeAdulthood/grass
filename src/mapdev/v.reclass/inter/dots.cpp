int dots (const char *old, char *text, int n)
{
    int i;

/* copy the old to the new text leaving at least 2 bytes at end */
    *text = 0;
    for (i = 0; *old && n > 2; i++, n--)
	*text++ = *old++;

/* add a blank to end of text */
    *text++ = ' ';
    n--; i++;

/* add dots every other byte */
    for ( ; n > 0; n--, i++)
	*text++ = i%2 ? ' ' : '.' ;

    *text = 0;

    return 0;
}
