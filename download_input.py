'''
load .env;
work out the path the Makefile already reads;
skip if the file is already there;
check the day is valid and unlocked;
throttle, using a saved timestamp of the last request;
make the request;
only save a successful response;
write to a temporary file, then rename it into place.
'''

envs = {}
with open(".env") as env_file:
    env_lines = env_file.readlines()
    for line in env_lines:
        line = line.replace("\"", "").strip().split('=')
        envs[line[0]] = line[1]

print(envs)
