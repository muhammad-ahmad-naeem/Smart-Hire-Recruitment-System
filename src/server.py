import json,os,re,subprocess,sys,threading
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from urllib.parse import urlparse,parse_qs
ROOT=os.path.dirname(os.path.abspath(__file__))
WEB=os.path.join(ROOT,"web")
class ApiError(Exception):
    def __init__(self,code,msg):
        self.code=code
        self.msg=msg
def find_exe():
    for n in("smarthire.exe","smarthire","a.exe","a.out"):
        p=os.path.join(ROOT,n)
        if os.path.isfile(p):
            return p
    sys.exit("Compile the backend first: g++ main.cpp implementation.cpp -o smarthire")
class Engine:
    def __init__(self,exe):
        self.lock=threading.Lock()
        self.p=subprocess.Popen([exe,"--api"],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1,cwd=ROOT)
    def run(self,line):
        with self.lock:
            try:
                self.p.stdin.write(line+"\n")
                self.p.stdin.flush()
                out=[]
                while True:
                    l=self.p.stdout.readline()
                    if l=="":
                        raise ApiError(500,"The C++ engine stopped")
                    l=l.rstrip("\r\n")
                    if l=="END":
                        break
                    out.append(l)
            except (BrokenPipeError,OSError):
                raise ApiError(500,"The C++ engine stopped")
        if out and out[0].startswith("ERR"):
            msg=out[0][4:]
            raise ApiError(404 if msg=="not found" else 400,msg)
        return out
def word(v):
    s=re.sub(r"[\s|]+","_",str(v).strip())
    if not s:
        raise ApiError(400,"Empty value")
    return s
def num(v):
    try:
        return int(v)
    except (TypeError,ValueError):
        raise ApiError(400,"A number is required")
def skills_of(v):
    items=v if isinstance(v,list) else re.split(r"[,\s]+",str(v))
    items=[word(x).lower() for x in items if str(x).strip()]
    if not items:
        raise ApiError(400,"At least one skill is required")
    return items
def cand_line(op,cid,c):
    sk=skills_of(c.get("skills",[]))
    return "%s %d %s %d %d %d %d %s"%(op,num(cid),word(c.get("name","")),num(c.get("exp")),num(c.get("edu")),num(c.get("sal")),len(sk)," ".join(sk))
def cand(parts):
    return {"id":int(parts[0]),"name":parts[1],"exp":int(parts[2]),"edu":int(parts[3]),"sal":int(parts[4]),"skills":[s for s in parts[5].split(",") if s]}
def cands(lines):
    return [cand(l.split("|")[1:]) for l in lines if l.startswith("C|")]
def route(eng,method,path,q,body):
    if method=="GET" and path=="/api/stats":
        p=eng.run("STATS")[0].split("|")
        return {"candidates":int(p[1]),"jobs":int(p[2]),"skills":int(p[3]),"avlHeight":int(p[4]),"bstHeight":int(p[5])}
    if path=="/api/candidates":
        if method=="GET":
            off=num(q.get("offset",["0"])[0])
            lim=num(q.get("limit",["10"])[0])
            out=eng.run("LIST %d %d"%(off,lim))
            return {"total":int(out[0].split("|")[1]),"items":cands(out)}
        if method=="POST":
            eng.run(cand_line("ADD",body.get("id"),body))
            return {"ok":True}
    m=re.fullmatch(r"/api/candidates/(\d+)",path)
    if m:
        cid=int(m.group(1))
        if method=="GET":
            return cands(eng.run("GET %d"%cid))[0]
        if method=="PUT":
            eng.run(cand_line("UPD",cid,body))
            return {"ok":True}
        if method=="DELETE":
            eng.run("DEL %d"%cid)
            return {"ok":True}
    if method=="GET" and path=="/api/search/skill":
        items=cands(eng.run("SKILL "+word(q.get("name",[""])[0]).lower()))
        return {"total":len(items),"items":items}
    if method=="GET" and path in("/api/search/experience","/api/search/salary"):
        exp=path.endswith("experience")
        lo=num(q.get("min",["0" if exp else "1"])[0])
        hi=num(q.get("max",["60" if exp else "10000"])[0])
        items=cands(eng.run("%s %d %d"%("EXP" if exp else "SAL",lo,hi)))
        return {"total":len(items),"items":items}
    if path=="/api/jobs":
        if method=="GET":
            jobs=[]
            for l in eng.run("JOBS"):
                p=l.split("|")
                jobs.append({"number":int(p[1]),"title":p[2],"minExp":int(p[3]),"minEdu":int(p[4]),"skills":p[5].split(",")})
            return {"items":jobs}
        if method=="POST":
            sk=skills_of(body.get("skills",[]))
            out=eng.run("JOB %s %d %d %d %s"%(word(body.get("title","")),num(body.get("minExp")),num(body.get("minEdu")),len(sk)," ".join(sk)))
            return {"number":int(out[0].split("|")[1])}
    if method=="POST" and path=="/api/rank":
        out=eng.run("RANK %d %d"%(num(body.get("job")),num(body.get("k"))))
        items=[]
        pool=0
        cmp=0
        for l in out:
            p=l.split("|")
            if p[0]=="R":
                c=cand(p[6:])
                c.update({"rank":int(p[1]),"score":float(p[2]),"skillPts":float(p[3]),"expPts":float(p[4]),"eduPts":float(p[5])})
                items.append(c)
            elif p[0]=="H":
                pool=int(p[1])
                cmp=int(p[2])
        return {"pool":pool,"comparisons":cmp,"items":items}
    if method=="POST" and path=="/api/generate":
        eng.run("GEN %d"%num(body.get("count")))
        return {"ok":True}
    if method=="GET" and path=="/api/benchmarks":
        return {"lines":eng.run("BENCH")}
    raise ApiError(404,"Unknown endpoint")
class Handler(BaseHTTPRequestHandler):
    engine=None
    def send_json(self,code,obj):
        b=json.dumps(obj).encode()
        self.send_response(code)
        self.send_header("Content-Type","application/json")
        self.send_header("Content-Length",str(len(b)))
        self.end_headers()
        self.wfile.write(b)
    def static(self,path):
        rel="index.html" if path in("","/") else path.lstrip("/")
        base=os.path.realpath(WEB)
        fp=os.path.realpath(os.path.join(base,rel))
        if not fp.startswith(base+os.sep) or not os.path.isfile(fp):
            self.send_error(404)
            return
        b=open(fp,"rb").read()
        ct={".html":"text/html; charset=utf-8",".css":"text/css",".js":"application/javascript"}.get(os.path.splitext(fp)[1],"application/octet-stream")
        self.send_response(200)
        self.send_header("Content-Type",ct)
        self.send_header("Content-Length",str(len(b)))
        self.end_headers()
        self.wfile.write(b)
    def handle_any(self,method):
        u=urlparse(self.path)
        if not u.path.startswith("/api"):
            if method=="GET":
                self.static(u.path)
            else:
                self.send_error(405)
            return
        try:
            body={}
            n=int(self.headers.get("Content-Length") or 0)
            if n:
                try:
                    body=json.loads(self.rfile.read(n))
                except ValueError:
                    raise ApiError(400,"Invalid JSON")
            self.send_json(200,route(self.engine,method,u.path,parse_qs(u.query),body))
        except ApiError as e:
            self.send_json(e.code,{"error":e.msg})
        except (ValueError,IndexError,KeyError):
            self.send_json(500,{"error":"Unexpected engine response"})
    def do_GET(self):
        self.handle_any("GET")
    def do_POST(self):
        self.handle_any("POST")
    def do_PUT(self):
        self.handle_any("PUT")
    def do_DELETE(self):
        self.handle_any("DELETE")
    def log_message(self,fmt,*args):
        return
if __name__=="__main__":
    Handler.engine=Engine(find_exe())
    port=int(os.environ.get("PORT","8000"))
    srv=ThreadingHTTPServer(("127.0.0.1",port),Handler)
    print("SmartHire running at http://localhost:%d  (Ctrl+C to stop)"%port)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass