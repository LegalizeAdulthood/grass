int
dots (char *old, char *destination, int n)
{
    int i;

/* copy the old to the destination leaving at least 2 bytes at end */
    *destination = 0;
    for (i = 0; *old && n > 2; i++, n--)
	*destination++ = *old++;

/* add a blank to end of text */
    *destination++ = ' ';
    n--; i++;

/* add dots every other byte */
    for ( ; n > 0; n--, i++)
	*destination++ = i%2 ? ' ' : '.' ;

    *destination = 0;

    return 0;
}
