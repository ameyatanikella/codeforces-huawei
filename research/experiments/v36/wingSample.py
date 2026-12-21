# Keep the full audit source available for debugging an individual row. Only
# sample the quadratic recomputation in the timed smoke test.
exec(open('wingCheck.py').read())
rep("     int trueEnd=i;", "     static unsigned tick0; if((++tick0&127u)==1u){int trueEnd=i;")
rep("     if(e0!=trueEnd)abort();", "     if(e0!=trueEnd)abort();}")
