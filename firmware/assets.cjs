const fs=require('fs'),vm=require('vm')
const src=fs.readFileSync('../simulator/AmberCube-Paths.html','utf8')
const code=src.slice(src.indexOf('const stars='),src.indexOf('const months='))+src.slice(src.indexOf('function sprite'),src.indexOf('function drawGuides'))
const {stars,sprite}=vm.runInNewContext(code+';({stars,sprite})',{reduced:true})
const rows=stars.map((s,i)=>{
 const dots=new Map()
 sprite({fillRect(x,y){const c=parseInt(this.fillStyle.slice(1),16)
 const rgb=((c>>8)&63488)|((c>>5)&2016)|((c>>3)&31)
 dots.set(x+','+y,'{'+x+','+y+','+rgb+'}') }},0,0,2,i,false,0)
 if(dots.size>=160)throw Error('sprite overflow')
 return '{'+s.slice(1,4).join(',')+','+s[5].reduce((m,j)=>m|(1<<j),0)+','+dots.size+',{'+[...dots.values()].join(',')+'}}'
})
fs.writeFileSync('main/assets.inc',rows.join(',\n'))
