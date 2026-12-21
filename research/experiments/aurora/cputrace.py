inject(' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%.7f\n",double(clock()-CPU_START)/CLOCKS_PER_SEC);''')
